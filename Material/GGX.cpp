#include "GGX.h"
#include "../Util/Utility.h"
#include "../Pdf/FixedPdf.h"
#include "../Util/ONB.h"

bool GGX::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
	Vec3 i = r_in.m_ray.getDirection().normalize(); // in
	Vec3 n = rec.m_normal; // normal
	ONB onb; onb.BuildFromW(n);
	Vec3 m = onb.Local(GGXHalfVecSample(m_alpha).normalize()); // half
	Vec3 o = Reflect(i, m); // out

	float im = Abs(Dot(i, m));
	float in = Abs(Dot(i, n));
	float on = Abs(Dot(o, n));

	Vec3 F = Fresnel(im);
	float G = G2Heitz(o, i, n);
	float D = DTerm(m, n);

	float pdf = D * Abs(Dot(m, n)) / (4.0f * Abs(Dot(m, o))); // pdfはここで計算
	sRec.m_attenuation = m_albedo * F * G * D / (4.0f * in * on);
	sRec.m_pdf = std::make_shared<FixedPdf>(pdf, o);
	sRec.m_isSkipPdf = false;
	return true;
}

double GGX::ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const
{
	// Cosine項はここで考慮
	return Abs(Dot(rec.m_normal, scattered.m_ray.getDirection().normalized()));
}

Vec3 GGX::Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const
{
	Vec3 i = wi; // in
	Vec3 n = rec.m_normal; // normal
	Vec3 m = Normalize(wi + wo); // half
	Vec3 o = wo; // out

	float im = Abs(Dot(i, m));
	float in = Abs(Dot(i, n));
	float on = Abs(Dot(o, n));

	Vec3 F = Fresnel(im);
	float G = G2Heitz(o, i, n);
	float D = DTerm(m, n);

	if (pdf != nullptr)
	{
		*pdf = D * Abs(Dot(m, n)) / (4.0f * Abs(Dot(m, o)));
	}
	if (dir != nullptr)
	{
		*dir = o;
	}

	return m_albedo * F * G * D / (4.0 * Abs(Dot(m,o)));

}

// Schlick Fresnel
Vec3 GGX::Fresnel(const float im) const
{
	float delta = Max(1.0f - im, 0.0f);
	return m_f0 + (Vec3::One() - m_f0) * Pow(delta, 5);
}

float GGX::G2Term(const Vec3& o, const Vec3& i, const Vec3& n) const
{
	return G1Term(o, n) * G1Term(i, n);
}

float GGX::G2Heitz(const Vec3& o, const Vec3& i, const Vec3& n) const
{
	return 1.0f / (1.0f + Lambda(o, n) + Lambda(i, n));
}

float GGX::Lambda(const Vec3& v, const Vec3& n) const
{
	float cosTheta = Abs(Dot(v, n));
	float sinTheta = Sqrt(Max(1.0f - cosTheta * cosTheta, 0.0f));
	float tanTheta = sinTheta / cosTheta;
	float delta = Max(m_alpha * tanTheta, 0.0f);
	return Max((-1.0f + Sqrt(1.0f + delta * delta)) / 2.0f, 0.0f);

}

float GGX::G1Term(const Vec3& v, const Vec3& n) const
{
	float cosTheta = Abs(Dot(v, n));
	float sinTheta = Sqrt(Max(1.0f - cosTheta * cosTheta, 0.0f));
	float tanTheta = sinTheta / cosTheta;
	float delta = m_alpha * tanTheta;
	return 2.0f / (1.0f + Sqrt(1.0f + delta * delta));
}

float GGX::DTerm(const Vec3& m, const Vec3& n) const
{
	float cosTheta = Abs(Dot(m, n));
	float cos2Theta = cosTheta * cosTheta;
	float cos4Theta = cos2Theta * cos2Theta;
	float sinTheta = Sqrt(Max(1.0f - cos2Theta, 0.0f));
	float tanTheta = sinTheta / cosTheta;
	float tan2Theta = tanTheta * tanTheta;

	if (isinf(tan2Theta) || isinf(cos4Theta))
	{
		return 0.0f;
	}

	float term = 1.0f + tan2Theta / (m_alpha * m_alpha);
	return 1.0f / (Math::Pi * m_alpha * m_alpha * cos4Theta * term * term);
}
