#pragma once
#include "hittable.h"

class RotateY : public Hittable
{
public:
	RotateY(std::shared_ptr<Hittable> object, double angle);

	virtual bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override;

	virtual AABB GetBoundingBox() const override { return m_bbox; }

private:
	std::shared_ptr<Hittable> m_object;
	double m_sinTheta, m_cosTheta;
	AABB m_bbox;
};
