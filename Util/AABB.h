#pragma once
#include <Siv3D.hpp>
#include "Interval.h"
#include "RayT.h"

class AABB
{
public:
	AABB() = default;

	AABB(const Interval& x, const Interval& y, const Interval& z)
		: m_x(x), m_y(y), m_z(z)
	{
		PadToMinimums();
	}

	AABB(const Vec3& a, const Vec3& b)
	{
		m_x = Interval{ Min(a.x, b.x), Max(a.x, b.x) };
		m_y = Interval{ Min(a.y, b.y), Max(a.y, b.y) };
		m_z = Interval{ Min(a.z, b.z), Max(a.z, b.z) };

		PadToMinimums();
	}

	AABB(const AABB& box0, const AABB& box1)
	{
		m_x = Interval(box0.m_x, box1.m_x);
		m_y = Interval(box0.m_y, box1.m_y);
		m_z = Interval(box0.m_z, box1.m_z);
	}

	const Interval& AxisInterval(int n) const
	{
		if (n == 1) { return m_y; }
		if (n == 2) { return m_z; }
		return m_x;
	}

	bool Hit(const RayT& ray, Interval& ray_t) const
	{
		const Vec3 origin = ray.m_ray.getOrigin();
		const Vec3 dir = ray.m_ray.getDirection();

		for (int axis = 0; axis < 3; axis++)
		{
			const Interval ax = AxisInterval(axis);
			const double adInv = 1.0 / dir.elem(axis);

			auto t0 = (ax.GetMin() - origin.elem(axis)) * adInv;
			auto t1 = (ax.GetMax() - origin.elem(axis)) * adInv;

			if (t0 < t1)
			{
				if (t0 > ray_t.GetMin()) { ray_t.SetMin(t0); }
				if (t1 < ray_t.GetMax()) { ray_t.SetMax(t1); }
			}
			else
			{
				if (t1 > ray_t.GetMin()) { ray_t.SetMin(t1); }
				if (t0 < ray_t.GetMax()) { ray_t.SetMax(t0); }
			}

			if (ray_t.GetMax() <= ray_t.GetMin())
			{
				return false;
			}
		}

		return true;
	}

	// 最長距離となるaxisのindexを取得
	int LongestAxis() const
	{
		if (m_x.Size() > m_y.Size())
		{
			return m_x.Size() > m_z.Size() ? 0 : 2;
		}

		return m_y.Size() > m_z.Size() ? 1 : 2;
	}

	// AABB の表面積計算
	float surfaceArea()
	{
		float dx = m_x.Size();
		float dy = m_y.Size();
		float dz = m_z.Size();
		return 2 * (dx * dy + dx * dz + dy * dz);
	}

	static const AABB Empty, Universe;

protected:
	// delta分膨らませたものをAABBとする
	// (そのままの大きさだと当たってほしいのに当たらない可能性があるので)
	void PadToMinimums()
	{
		double delta = 0.0001;
		if (m_x.Size() < delta) { m_x = m_x.Expand(delta); }
		if (m_y.Size() < delta) { m_y = m_y.Expand(delta); }
		if (m_z.Size() < delta) { m_z = m_z.Expand(delta); }
	}

protected:
	Interval m_x, m_y, m_z;
};

AABB operator+(const AABB& bbox, const Vec3& offset);
AABB operator+(const Vec3& offset, const AABB& bbox);
