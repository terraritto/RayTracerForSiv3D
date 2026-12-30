#include "RotateY.h"

RotateY::RotateY(std::shared_ptr<Hittable> object, double angle)
	: m_object(object)
{
	auto radians = ToRadians(angle);
	m_sinTheta = Sin(radians);
	m_cosTheta = Cos(radians);
	m_bbox = object->GetBoundingBox();

	Vec3 minValue = Vec3::One() * std::numeric_limits<double>::max();
	Vec3 maxValue = Vec3::One() * std::numeric_limits<double>::min();

	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 2; j++)
		{
			for (int k = 0; k < 2; k++)
			{
				auto x = i * m_bbox.AxisInterval(0).GetMax() + (1 - i) * m_bbox.AxisInterval(0).GetMin();
				auto y = j * m_bbox.AxisInterval(1).GetMax() + (1 - j) * m_bbox.AxisInterval(1).GetMin();
				auto z = k * m_bbox.AxisInterval(2).GetMax() + (1 - k) * m_bbox.AxisInterval(2).GetMin();

				auto newX = m_cosTheta * x + m_sinTheta * z;
				auto newZ = -m_sinTheta * x + m_cosTheta * z;

				Vec3 tester{ newX, y, newZ };


				minValue.x = Min(minValue.x, tester.x);
				minValue.y = Min(minValue.y, tester.y);
				minValue.z = Min(minValue.z, tester.z);

				maxValue.x = Max(maxValue.x, tester.x);
				maxValue.y = Max(maxValue.y, tester.y);
				maxValue.z = Max(maxValue.z, tester.z);
			}
		}
	}

	m_bbox = AABB{ minValue, maxValue };
}

bool RotateY::Hit(const RayT& r, Interval ray_t, HitRecord& rec) const
{
	Ray baseRay = r.m_ray;
	Vec3 origin = baseRay.getOrigin();
	Vec3 direction = baseRay.getDirection();

	origin.x = m_cosTheta * baseRay.getOrigin().x - m_sinTheta * baseRay.getOrigin().z;
	origin.z = m_sinTheta * baseRay.getOrigin().x + m_cosTheta * baseRay.getOrigin().z;

	direction.x = m_cosTheta * baseRay.getDirection().x - m_sinTheta * baseRay.getDirection().z;
	direction.z = m_sinTheta * baseRay.getDirection().x + m_cosTheta * baseRay.getDirection().z;

	RayT newRay;
	newRay.m_ray = Ray{ origin, direction };
	newRay.m_time = r.m_time;

	if (!m_object->Hit(newRay, ray_t, rec))
	{
		return false;
	}

	auto p = rec.m_p;

	p.x = m_cosTheta * rec.m_p.x + m_sinTheta * rec.m_p.z;
	p.z = -m_sinTheta * rec.m_p.x + m_cosTheta * rec.m_p.z;

	auto normal = rec.m_normal;
	normal.x = m_cosTheta * rec.m_normal.x + m_sinTheta * rec.m_normal.z;
	normal.z = -m_sinTheta * rec.m_normal.x + m_cosTheta * rec.m_normal.z;

	rec.m_p = p;
	rec.m_normal = normal;

	return true;
}
