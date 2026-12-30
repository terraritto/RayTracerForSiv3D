#pragma once
#include "hittable.h"

class SphereObject : public Hittable
{
public:
	SphereObject(const Vec3& center, double radius, std::shared_ptr<Mat> mat);
	SphereObject(const Vec3& center, const Vec3& center2, double radius, std::shared_ptr<Mat> mat);

	bool Hit(const RayT& ray, Interval ray_t, HitRecord& rec) const override;

	virtual AABB GetBoundingBox() const override;

	virtual double PdfValue(const Vec3& origin, const Vec3& direction) const override;

	virtual Vec3 Random(const Vec3& origin) const override;

	virtual LightInfo RandomLight(const Vec3& origin) const override;

protected:
	Vec3 GetSphereCenter(double time) const;

	void GetSphereUV(const Vec3& p, Vec2& uv) const;

	Vec3 RandomToSphere(double radius, double distanceSquared) const;

private:
	Vec3 m_centerVec;
	double m_radius;
	std::shared_ptr<Mat> m_material;
	bool m_isMoving;
	Vec3 m_center1;
	AABB m_bbox;
};
