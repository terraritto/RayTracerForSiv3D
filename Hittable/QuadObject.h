#pragma once
#include "hittable.h"
#include "HittableList.h"

class QuadObject : public Hittable
{
public:
	QuadObject(const Vec3& q, const Vec3& u, const Vec3& v, std::shared_ptr<Mat> mat);

	bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override;

	virtual bool IsInterior(double a, double b, HitRecord& rec) const;

	virtual void SetBoundingBox();

	virtual AABB GetBoundingBox() const override;

	virtual double PdfValue(const Vec3& origin, const Vec3& direction) const override;

	virtual Vec3 Random(const Vec3& origin) const override;

	virtual LightInfo RandomLight(const Vec3& origin) const override;

private:
	Vec3 m_q, m_u, m_v, m_w;
	std::shared_ptr<Mat> m_material;
	AABB m_bbox;
	Vec3 m_normal;
	double m_d;
	double m_area;
};

std::shared_ptr<HittableList> CreateBox(const Vec3& a, const Vec3& b, std::shared_ptr<Mat> mat);
