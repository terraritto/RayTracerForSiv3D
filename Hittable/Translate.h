#pragma once
#include "hittable.h"

class Translate : public Hittable
{
public:
	Translate(std::shared_ptr<Hittable> object, const Vec3& offset);

	virtual bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override;

	virtual AABB GetBoundingBox() const override { return m_bbox; }

private:
	std::shared_ptr<Hittable> m_object;
	Vec3 m_offset;
	AABB m_bbox;
};
