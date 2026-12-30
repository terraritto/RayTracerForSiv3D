#include "DiffuseLight.h"

Vec3 DiffuseLight::Emitted(const RayT& r_in, const HitRecord& rec, const Vec2& uv, const Vec3& p) const
{
	if (!rec.m_frontFace)
	{
		return Vec3::Zero();
	}

	return m_texture->GetValue(uv, p);
}

Vec3 DiffuseLight::SimpleEmitted() const
{
	return m_texture->GetValue(Vec2::Zero(), Vec3::Zero());
}
