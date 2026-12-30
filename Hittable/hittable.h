#pragma once
#include <Siv3D.hpp>
#include "../Util/RayT.h"
#include "../Util/Interval.h"
#include "../Util/AABB.h"
#include "../Util/LightInfo.h"
#include "../Material/Material.h"

struct RayT;
class Mat;

struct HitRecord
{
	Vec3 m_p;
	Vec3 m_normal;
	std::shared_ptr<Mat> m_material;
	double m_t;
	Vec2 m_uv;
	bool m_frontFace;
	LightInfo info;

	void SetFaceNormal(const RayT& r, const Vec3 outwardNormal)
	{
		m_frontFace = Dot(r.m_ray.getDirection(), outwardNormal) < 0.0;
		m_normal = m_frontFace ? outwardNormal : -outwardNormal;
	}
};

class Hittable
{
 public:
	 virtual bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const = 0;

	 virtual AABB GetBoundingBox() const = 0;

	 virtual double PdfValue(const Vec3&, const Vec3&) const
	 {
		 return 0.0;
	 }

	 virtual Vec3 Random(const Vec3&) const
	 {
		 return Vec3::Right();
	 }

	 virtual LightInfo RandomLight(const Vec3&) const
	 {
		 return LightInfo();
	 }
};
