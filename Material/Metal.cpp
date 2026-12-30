#include "Metal.h"
#include "../Util/Utility.h"

bool Metal::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
	Vec3 reflected = Reflect(r_in.m_ray.getDirection(), rec.m_normal);
	reflected = reflected.normalize() + (m_fuzz * RandomVec3().normalized());

	sRec.m_attenuation = m_albedo;
	sRec.m_pdf = nullptr;
	sRec.m_isSkipPdf = true;
	sRec.m_skipPdfRay = RayT{ rec.m_p, reflected, r_in.m_time };
	return true;
}
