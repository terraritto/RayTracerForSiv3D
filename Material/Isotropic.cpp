#include "Isotropic.h"
#include "../Pdf/SpherePdf.h"

bool Isotropic::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
	sRec.m_attenuation = m_texture->GetValue(rec.m_uv, rec.m_p);
	sRec.m_pdf = std::make_shared<SpherePdf>();
	sRec.m_isSkipPdf = false;
	return true;
}

double Isotropic::ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const
{
	return 1.0 / (4.0 * Math::Pi);
}

Vec3 Isotropic::Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const
{
	if (pdf != nullptr)
	{
		*pdf = 1.0 / (4.0 * Math::Pi);
	}
	if (dir != nullptr)
	{
		*dir = std::make_shared<SpherePdf>()->Generate();
	}
	return m_texture->GetValue(rec.m_uv, rec.m_p) / (4.0 * Math::Pi);
}
