#pragma once
#include "Material.h"
#include "../Texture/SolidColor.h"

class Lambertian : public Mat
{
public:
	Lambertian(const Vec3& albedo) : m_texture(std::make_shared<SolidColor>(albedo)) {}
	Lambertian(std::shared_ptr<ITexture> texture) : m_texture(texture) {}

	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const override;
	double ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const override;
	virtual Vec3 Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const override;

protected:
	std::shared_ptr<ITexture> m_texture;
};
