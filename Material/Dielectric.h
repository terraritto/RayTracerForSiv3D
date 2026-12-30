#pragma once
#include "Material.h"

class Dielectric : public Mat
{
public:
	Dielectric(double refractionIndex) : m_refractionIndex(refractionIndex){}

	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const override;

protected:
	const double Reflectance(double cosine, double refractionIndex) const;

protected:
	double m_refractionIndex;
};
