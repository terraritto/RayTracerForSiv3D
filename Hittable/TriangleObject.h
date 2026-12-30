#pragma once
#include "hittable.h"

class TriangleObject : public Hittable
{
public:
	TriangleObject(const Vec3& a, const Vec3& b, const Vec3& c, std::shared_ptr<Mat> mat);

	bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override;

	virtual void SetBoundingBox();

	virtual void SetMaterial(std::shared_ptr<Mat> mat) { m_material = mat; }

	virtual AABB GetBoundingBox() const override;

	virtual double PdfValue(const Vec3& origin, const Vec3& direction) const override;

	virtual Vec3 Random(const Vec3& origin) const override;

	virtual LightInfo RandomLight(const Vec3& origin) const override;

private:
	Vec3 m_a, m_b, m_c;
	std::shared_ptr<Mat> m_material;
	AABB m_bbox;
	Vec3 m_normal;
	double m_area;
};
