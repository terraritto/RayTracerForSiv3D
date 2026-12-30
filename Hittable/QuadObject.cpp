#include "QuadObject.h"

QuadObject::QuadObject(const Vec3& q, const Vec3& u, const Vec3& v, std::shared_ptr<Mat> mat)
	: m_q(q)
	, m_u(u)
	, m_v(v)
	, m_material(mat)
{
	auto n = Cross(m_u, m_v);
	m_normal = n.normalized();
	m_d = Dot(m_normal, m_q);
	m_w = n / Dot(n, n);

	m_area = n.length();

	SetBoundingBox();
}

bool QuadObject::Hit(const RayT& r, Interval ray_t, HitRecord& rec) const
{
	auto ray = r.m_ray;
	auto denom = Dot(m_normal, ray.getDirection());

	if (Abs(denom) < 1e-8)
	{
		return false;
	}

	auto t = (m_d - Dot(m_normal, ray.getOrigin())) / denom;
	if (!ray_t.Contains(t))
	{
		return false;
	}

	auto intersection = ray.point_at(t);
	Vec3 planarHitPointVector = intersection - m_q;
	auto alpha = Dot(m_w, Cross(planarHitPointVector, m_v));
	auto beta  = Dot(m_w, Cross(m_u, planarHitPointVector));

	if (!IsInterior(alpha, beta, rec))
	{
		return false;
	}

	rec.m_t = t;
	rec.m_p = intersection;
	rec.m_material = m_material;
	rec.SetFaceNormal(r, m_normal);
	rec.info.m_pdf = 1.0 / m_area;
	rec.info.m_le = m_material->SimpleEmitted();

	return true;
}

bool QuadObject::IsInterior(double a, double b, HitRecord& rec) const
{
	Interval unitInterval{ 0.0, 1.0 };

	if (!unitInterval.Contains(a) || !unitInterval.Contains(b))
	{
		return false;
	}

	rec.m_uv = Vec2{ a, b };
	return true;
}

void QuadObject::SetBoundingBox()
{
	auto bboxDiagonal01 = AABB(m_q, m_q + m_u + m_v);
	auto bboxDiagonal02 = AABB(m_q + m_u, m_q + m_v);
	m_bbox = AABB{ bboxDiagonal01, bboxDiagonal02 };
}

AABB QuadObject::GetBoundingBox() const
{
	return m_bbox;
}

double QuadObject::PdfValue(const Vec3& origin, const Vec3& direction) const
{
	HitRecord rec;
	auto infinite = std::numeric_limits<double>::infinity();

	if (!Hit(RayT{ origin, direction }, Interval{ 0.001, infinite }, rec))
	{
		return 0;
	}

	auto distance_squared = rec.m_t * rec.m_t * direction.lengthSq();
	auto cosine = Abs(Dot(direction, rec.m_normal) / direction.length());

	return distance_squared / (cosine * m_area);
}

Vec3 QuadObject::Random(const Vec3& origin) const
{
	auto p = m_q + (s3d::Random() * m_u) + (s3d::Random() * m_v);
	return (p - origin);
}

LightInfo QuadObject::RandomLight(const Vec3& origin) const
{
	LightInfo info;
	auto p = m_q + (s3d::Random() * m_u) + (s3d::Random() * m_v);
	info.m_normal = m_normal;
	info.m_position = p;
	info.m_distance = p.distanceFrom(origin);
	info.m_le = m_material->SimpleEmitted();
	info.m_pdf = 1.0 / m_area;
	return info;
}

std::shared_ptr<HittableList> CreateBox(const Vec3& a, const Vec3& b, std::shared_ptr<Mat> mat)
{
	auto sides = std::make_shared<HittableList>();

	auto minValue = Vec3{ Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z) };
	auto maxValue = Vec3{ Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z) };

	auto dx = Vec3(maxValue.x - minValue.x, 0.0, 0.0);
	auto dy = Vec3(0.0, maxValue.y - minValue.y, 0.0);
	auto dz = Vec3(0.0, 0.0, maxValue.z - minValue.z);

	sides->Add(std::make_shared<QuadObject>(Vec3(minValue.x, minValue.y, maxValue.z),  dx,  dy, mat));
	sides->Add(std::make_shared<QuadObject>(Vec3(maxValue.x, minValue.y, maxValue.z), -dz,  dy, mat));
	sides->Add(std::make_shared<QuadObject>(Vec3(maxValue.x, minValue.y, minValue.z), -dx,  dy, mat));
	sides->Add(std::make_shared<QuadObject>(Vec3(minValue.x, minValue.y, minValue.z),  dz,  dy, mat));
	sides->Add(std::make_shared<QuadObject>(Vec3(minValue.x, maxValue.y, maxValue.z),  dx, -dz, mat));
	sides->Add(std::make_shared<QuadObject>(Vec3(minValue.x, minValue.y, minValue.z),  dx,  dz, mat));

	return sides;
}
