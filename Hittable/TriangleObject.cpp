#include "TriangleObject.h"

TriangleObject::TriangleObject(const Vec3& a, const Vec3& b, const Vec3& c, std::shared_ptr<Mat> mat)
	: m_a(a)
	, m_b(b)
	, m_c(c)
	, m_material(mat)
{
	auto ab = (m_b - m_a).normalized();
	auto ac = (m_c - m_a).normalized();
	m_normal = Cross(ab, ac).normalized();

	// ヘロンの公式
	auto l_ab = (m_a - m_b).distanceFrom(Vec3::Zero());
	auto l_ac = (m_a - m_c).distanceFrom(Vec3::Zero());
	auto l_bc = (m_b - m_c).distanceFrom(Vec3::Zero());
	auto s = (l_ab + l_ac + l_bc) / 2.0;
	m_area = sqrt(s * (s - l_ab) * (s - l_ac) * (s - l_bc));

	SetBoundingBox();
}

bool TriangleObject::Hit(const RayT& r, Interval ray_t, HitRecord& rec) const
{
	auto ray = r.m_ray;
	constexpr float kEpsilon = 1e-6f;

	Vec3 e1 = m_b - m_a;
	Vec3 e2 = m_c - m_a;

	Vec3 alpha = Cross(ray.getDirection(), e2);
	double det = Dot(e1, alpha);

	if (-kEpsilon < det && det < kEpsilon) {
		return false;
	}

	double invDet = 1.0f / det;
	Vec3 rr = ray.getOrigin() - m_a;

	// u が 0 <= u <= 1 を満たしているかを調べる。
	double u = Dot(alpha, rr) * invDet;
	if (u < 0.0f || u > 1.0f) {
		return false;
	}

	Vec3 beta = Cross(rr, e1);

	// v が 0 <= v <= 1 かつ u + v <= 1 を満たすことを調べる。
	// すなわち、v が 0 <= v <= 1 - u をみたしているかを調べればOK。
	double v = Dot(ray.getDirection(), beta) * invDet;
	if (v < 0.0 || u + v > 1.0) {
		return false;
	}

	// t が 0 <= t を満たすことを調べる。
	double t = Dot(e2, beta) * invDet;
	if (t < 0.0) {
		return false;
	}
	auto intersection = ray.point_at(t);
	rec.m_t = t;
	rec.m_p = intersection;
	rec.m_material = m_material;
	rec.m_uv = Vec2{ u,v };
	rec.SetFaceNormal(r, m_normal);

	return true;
}

void TriangleObject::SetBoundingBox()
{
	auto xMax = Max({ m_a.x, m_b.x, m_c.x });
	auto yMax = Max({ m_a.y, m_b.y, m_c.y });
	auto zMax = Max({ m_a.z, m_b.z, m_c.z });
	auto xMin = Min({ m_a.x, m_b.x, m_c.x });
	auto yMin = Min({ m_a.y, m_b.y, m_c.y });
	auto zMin = Min({ m_a.z, m_b.z, m_c.z });
	m_bbox = AABB{ Vec3(xMin, yMin, zMin), Vec3(xMax, yMax, zMax) };
}

AABB TriangleObject::GetBoundingBox() const
{
    return m_bbox;
}

double TriangleObject::PdfValue(const Vec3& origin, const Vec3& direction) const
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

Vec3 TriangleObject::Random(const Vec3& origin) const
{
	// https://rayspace.xyz/CG/contents/geometry_sampling_implementation/
	double t1 = 0.5 * s3d::Random(), t2 = 0.5 * s3d::Random();
	double tOffset = t2 - t1;
	if (tOffset > 0.0)
	{
		t2 += tOffset;
	}
	else
	{
		t1 -= tOffset;
	}

	// 一様分布から決めた係数で三角形をサンプリング
	return Normalize((t1 * m_a + t2 * m_b + (1.0 - t1 - t2) * m_c) - origin);
}

LightInfo TriangleObject::RandomLight(const Vec3& origin) const
{
	// https://rayspace.xyz/CG/contents/geometry_sampling_implementation/
	double t1 = 0.5 * s3d::Random(), t2 = 0.5 * s3d::Random();
	double tOffset = t2 - t1;
	if (tOffset > 0.0)
	{
		t2 += tOffset;
	}
	else
	{
		t1 -= tOffset;
	}

	LightInfo info;
	// 一様分布から決めた係数で三角形をサンプリング
	info.m_position = (t1 * m_a + t2 * m_b + (1.0 - t1 - t2) * m_c);
	info.m_normal = m_normal;
	info.m_distance = info.m_position.distanceFrom(origin);
	info.m_le = m_material->SimpleEmitted();
	info.m_pdf = 1.0 / m_area;
	return info;
}
