#include "AABB.h"

const AABB AABB::Empty = AABB(Interval::Empty, Interval::Empty, Interval::Empty);
const AABB AABB::Universe = AABB(Interval::Universe, Interval::Universe, Interval::Universe);

AABB operator+(const AABB& bbox, const Vec3& offset)
{
    return AABB(
		bbox.AxisInterval(0) + offset.x,
		bbox.AxisInterval(1) + offset.y,
		bbox.AxisInterval(2) + offset.z
		);
}

AABB operator+(const Vec3& offset, const AABB& bbox)
{
	return bbox + offset;
}
