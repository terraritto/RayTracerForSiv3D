#pragma once
#include "Material.h"
#include "../Texture/SolidColor.h"

class Isotropic : public Mat
{
public:
	Isotropic(const Vec3& albedo) : m_texture(std::make_shared<SolidColor>(albedo)) {}
	Isotropic(std::shared_ptr<ITexture> tex) : m_texture(tex) {}

	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const override;
	virtual double ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const override;
	virtual Vec3 Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const override;

protected:
	std::shared_ptr<ITexture> m_texture;
};
