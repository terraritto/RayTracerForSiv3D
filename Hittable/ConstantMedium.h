#pragma once
#include "hittable.h"
#include "../Texture/TextureBase.h"

class ConstantMedium : public Hittable
{
public:
	ConstantMedium(std::shared_ptr<Hittable> boundary, double density, std::shared_ptr<ITexture> tex);
	ConstantMedium(std::shared_ptr<Hittable> boundary, double density, const Vec3& albedo);

	bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override;

	virtual AABB GetBoundingBox() const override;

private:
	std::shared_ptr<Hittable> m_boundary;
	double m_negativeInvDensity;
	std::shared_ptr<Mat> m_phaseFunction;
};
