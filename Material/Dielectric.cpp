#include "Dielectric.h"
#include "../Util/Utility.h"

bool Dielectric::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
	sRec.m_attenuation = Vec3::One();
	sRec.m_pdf = nullptr;
	sRec.m_isSkipPdf = true;
	double ri = rec.m_frontFace ? (1.0 / m_refractionIndex) : m_refractionIndex;

	Vec3 unitDir = r_in.m_ray.getDirection().normalized();
	double cosTheta = Min(Dot(-unitDir, rec.m_normal), 1.0);
	double sinTheta = Sqrt(1.0 - cosTheta * cosTheta);

	bool cannotRefract = ri * sinTheta > 1.0;
	Vec3 dir;

	dir = (cannotRefract || Reflectance(cosTheta, ri) > Random()) ? Reflect(unitDir, rec.m_normal) : Refract(unitDir, rec.m_normal, ri);

	sRec.m_skipPdfRay = RayT{ rec.m_p, dir, r_in.m_time };
	return true;
}

const double Dielectric::Reflectance(double cosine, double refractionIndex) const
{
	// Schlick Approximation
	auto r0 = (1 - refractionIndex) / (1 + refractionIndex);
	r0 = r0 * r0;
	return r0 + (1 - r0) * Pow(1.0 - cosine, 5);
}
