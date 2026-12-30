#pragma once
#include "Material.h"

class Metal : public Mat
{
public:
	Metal(const Vec3& albedo, double fuzz) : m_albedo(albedo), m_fuzz(fuzz) {}

	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const override;

protected:
	Vec3 m_albedo;
	double m_fuzz;
};
