#include "Material.h"

bool Mat::Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const
{
    return false;
}

Vec3 Mat::Emitted(const RayT& r_in, const HitRecord& rec, const Vec2& uv, const Vec3& p) const
{
	return Vec3::Zero();
}

Vec3 Mat::SimpleEmitted() const
{
	return Vec3::Zero();
}

double Mat::ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const
{
	return 0.0;
}

Vec3 Mat::Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const
{
	return Vec3::Zero();
}
