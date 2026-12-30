#include "Translate.h"

Translate::Translate(std::shared_ptr<Hittable> object, const Vec3& offset)
	: m_object(object)
	, m_offset(offset)
{
	m_bbox = m_object->GetBoundingBox() + m_offset;
}

bool Translate::Hit(const RayT& r, Interval ray_t, HitRecord& rec) const
{
	Ray baseRay = r.m_ray;

	// offset分ずらしたrayを構築
	RayT newRay;
	newRay.m_ray = Ray{ baseRay.getOrigin() - m_offset, baseRay.getDirection() };
	newRay.m_time = r.m_time;

	// ずらした位置で光線を飛ばす
	if (!m_object->Hit(newRay, ray_t, rec))
	{
		return false;
	}

	// rayのヒット位置の差分を戻しておく
	rec.m_p += m_offset;

	return true;
}
