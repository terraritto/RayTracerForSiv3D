#include "SphereObject.h"
#include "../Util/ONB.h"

SphereObject::SphereObject(const Vec3& center, double radius, std::shared_ptr<Mat> mat)
	: m_radius(Max(0.0, radius))
	, m_material(mat)
	, m_isMoving(false)
	, m_center1(center)
{
	auto rVec = Vec3::One() * m_radius;
	m_bbox = AABB{ m_center1 - rVec, m_center1 + rVec };
}

SphereObject::SphereObject(const Vec3& center, const Vec3& center2, double radius, std::shared_ptr<Mat> mat)
	: m_center1(center)
	, m_radius(Max(0.0, radius))
	, m_material(mat)
	, m_isMoving(true)
{
	auto rVec = Vec3::One() * m_radius;
	AABB box1 = AABB{ m_center1 - rVec, m_center1 + rVec };
	AABB box2 = AABB{ center2 - rVec, center2 + rVec };
	m_bbox = AABB{ box1, box2 };

	m_centerVec = center2 - center;
}

bool SphereObject::Hit(const RayT& ray, Interval ray_t, HitRecord& rec) const
{
	Vec3 center = m_isMoving ? GetSphereCenter(ray.m_time) : m_center1;
	Ray r = ray.m_ray;
	Vec3 oc = center - r.getOrigin();
	auto a = r.getDirection().lengthSq();
	auto h = Dot(r.getDirection(), oc);
	auto c = oc.lengthSq() - m_radius * m_radius;

	auto discriminant = h * h - a * c;
	if (discriminant < 0.0)
	{
		return false;
	}

	auto sqrtd = Sqrt(discriminant);

	// hitを確認
	auto root = (h - sqrtd) / a;
	if (!ray_t.Surrounds(root))
	{
		root = (h + sqrtd) / a;
		if (!ray_t.Surrounds(root))
		{
			return false;
		}
	}

	rec.m_t = root;
	rec.m_p = r.point_at(rec.m_t);
	rec.m_material = m_material;
	Vec3 outwardNormal = (rec.m_p - center) / m_radius;
	rec.SetFaceNormal(r, outwardNormal);
	GetSphereUV(outwardNormal, rec.m_uv);

	return true;
}

AABB SphereObject::GetBoundingBox() const
{
	return m_bbox;
}

double SphereObject::PdfValue(const Vec3& origin, const Vec3& direction) const
{
	HitRecord rec;
	auto infinite = std::numeric_limits<double>::infinity();

	if (!Hit(RayT{ origin, direction }, Interval{ 0.001, infinite }, rec))
	{
		return 0;
	}

	auto cosThetaMax = Sqrt(1.0 - m_radius * m_radius / (m_center1 - origin).lengthSq());
	auto solidAngle = Math::TwoPi * (1.0 - cosThetaMax);

	return 1.0 / solidAngle;
}

Vec3 SphereObject::Random(const Vec3& origin) const
{
	Vec3 direction = m_center1 - origin;
	double distanceSquared = direction.lengthSq();
	ONB uvw;
	uvw.BuildFromW(direction);
	Vec3 randSphere = RandomToSphere(m_radius, distanceSquared);
	return uvw.Local(randSphere);
}

LightInfo SphereObject::RandomLight(const Vec3& origin) const
{
	// ランダム方向を算出
	auto r1 = s3d::Random();
	auto r2 = s3d::Random();
	auto z = -2.0f * r1 + 1.0f;
	auto phi = Math::TwoPi * r2;
	auto x = Cos(phi) * Sqrt(Max(1.0 - z * z, 0.0));
	auto y = Sin(phi) * Sqrt(Max(1.0 - z * z, 0.0));

	LightInfo info;
	info.m_position = m_center1 + m_radius * Vec3{ x,y,z };
	info.m_normal = Normalize(Vec3{ x,y,z });
	info.m_distance = info.m_position.distanceFrom(origin);
	info.m_le = m_material->SimpleEmitted();
	info.m_pdf = 1.0 / (4.0 * Math::Pi * m_radius * m_radius);
	return info;
}

Vec3 SphereObject::GetSphereCenter(double time) const
{
	return m_center1 + time * m_centerVec;
}

void SphereObject::GetSphereUV(const Vec3& p, Vec2& uv) const
{
	auto theta = Acos(-p.y);
	auto phi = atan2(-p.z, p.x) + Math::Pi;

	uv = Vec2{ phi / Math::TwoPi, theta / Math::Pi };
}

Vec3 SphereObject::RandomToSphere(double radius, double distanceSquared) const
{
	auto r1 = s3d::Random();
	auto r2 = s3d::Random();
	auto z = 1.0 + r2 * (Sqrt(1.0 - radius * radius / distanceSquared) - 1.0);

	auto phi = Math::TwoPi * r1;
	auto x = Cos(phi) * Sqrt(1.0 - z * z);
	auto y = Sin(phi) * Sqrt(1.0 - z * z);
	return Vec3{ x,y,z };
}
