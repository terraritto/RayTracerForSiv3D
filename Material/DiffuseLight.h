#pragma once
#include "Material.h"
#include "../Texture/SolidColor.h"

class DiffuseLight : public Mat
{
public:
	DiffuseLight(const Vec3& emit) : m_texture(std::make_shared<SolidColor>(emit)) {}
	DiffuseLight(std::shared_ptr<ITexture> texture) : m_texture(texture) {}

	Vec3 Emitted(const RayT& r_in, const HitRecord& rec, const Vec2& uv, const Vec3& p) const override;
	Vec3 SimpleEmitted() const override;
	bool IsLight() const override { return true; }

protected:
	std::shared_ptr<ITexture> m_texture;
};
