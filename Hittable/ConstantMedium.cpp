#include "ConstantMedium.h"
#include "../Material/Isotropic.h"

ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> boundary, double density, std::shared_ptr<ITexture> tex)
	: m_boundary(boundary)
	, m_negativeInvDensity(-1.0 / density)
	, m_phaseFunction(std::make_shared<Isotropic>(tex))
{
}

ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> boundary, double density, const Vec3& albedo)
	: m_boundary(boundary)
	, m_negativeInvDensity(-1.0 / density)
	, m_phaseFunction(std::make_shared<Isotropic>(albedo))
{
}

bool ConstantMedium::Hit(const RayT& r, Interval ray_t, HitRecord& rec) const
{
	HitRecord record_01, record_02;

	// 1回目の境界に当たるかの処理
	if (!m_boundary->Hit(r, Interval::Universe, record_01))
	{
		return false;
	}

	// 2回目で境界内部から飛ばす
	if (!m_boundary->Hit(r, Interval(record_01.m_t + 0.0001, std::numeric_limits<double>::infinity()), record_02))
	{
		return false;
	}

	if (record_01.m_t < ray_t.GetMin()) { record_01.m_t = ray_t.GetMin(); }
	if (record_02.m_t > ray_t.GetMax()) { record_02.m_t = ray_t.GetMax(); }

	// 2回目の方が大きくなるはず,小さい場合は外に出てるのでx
	// また、次のRay発行時に内部から始まるが、
	// 相当変な形状でない限りここでぶつかることはない
	if (record_01.m_t > record_02.m_t)
	{
		return false;
	}

	// 散乱確率を計算
	auto rayLength = r.m_ray.getDirection().length();
	auto distanceInsideBoundary = (record_02.m_t - record_01.m_t) * rayLength;
	auto hitDistance = m_negativeInvDensity * Log(s3d::Random());

	// Rayの境界よりもhitDistanceが大きい場合は
	// hit位置を越してしまっているので打ち切り
	if (hitDistance > distanceInsideBoundary)
	{
		return false;
	}

	rec.m_t = record_01.m_t + hitDistance / rayLength; // 次の位置のtが境界より手前になるように処理
	rec.m_p = r.m_ray.point_at(rec.m_t);
	rec.m_normal = Vec3{ 1.0, 0.0, 0.0 };
	rec.m_frontFace = true;
	rec.m_material = m_phaseFunction;

	return true;
}

AABB ConstantMedium::GetBoundingBox() const
{
    return m_boundary->GetBoundingBox();
}
