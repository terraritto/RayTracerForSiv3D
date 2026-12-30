#include "Lambertian.h"
#include "../Util/Utility.h"
#include "../Util/ONB.h"
#include "../Pdf/CosinePdf.h"

bool Lambertian::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
	sRec.m_attenuation = m_texture->GetValue(rec.m_uv, rec.m_p);
	sRec.m_pdf = std::make_shared<CosinePdf>(rec.m_normal);
	sRec.m_isSkipPdf = false;
	return true;
}

double Lambertian::ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const
{
	auto cosine = Dot(rec.m_normal, scattered.m_ray.getDirection().normalized());
	return cosine < 0 ? 0 : cosine / Math::Pi;
}

Vec3 Lambertian::Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const
{
	if (pdf != nullptr)
	{
		*pdf = Min(0.0, Dot(rec.m_normal, wi.normalized()) / Math::Pi);
	}
	if (dir != nullptr)
	{
		*dir = std::make_shared<CosinePdf>(rec.m_normal)->Generate();
	}
	return m_texture->GetValue(rec.m_uv, rec.m_p) / Math::Pi;
}
