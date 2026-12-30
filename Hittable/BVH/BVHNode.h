#pragma once
#include "../../Util/AABB.h"
#include "../hittable.h"
#include "../HittableList.h"

class BVHNode : public Hittable
{
public:
	BVHNode(HittableList& list)
		: BVHNode(list.GetObjects(), 0, list.GetObjects().size())
	{}

	BVHNode(std::vector<std::shared_ptr<Hittable>> objects, int start, int end)
	{
		m_bbox = AABB::Empty;

		// 現在の範囲のBBOXのmergeを行う
		for (int i = start; i < end; i++)
		{
			m_bbox = AABB(m_bbox, objects[i]->GetBoundingBox());
		}

		// 出来上がったBBOXの軸の内最大のものを選択
		int axis = m_bbox.LongestAxis();

		auto comparator =
			(axis == 0) ? BoxXCompare
			: (axis == 1) ? BoxYCompare
			: BoxZCompare;

		int objectSpan = end - start;

		if (objectSpan == 1)
		{
			// サイズが1の場合は左右同じものを入れる
			m_left = m_right = objects[start];
		}
		else if (objectSpan == 2)
		{
			// サイズが2なら左右で入れてしまう
			m_left = objects[start];
			m_right = objects[start + 1];
		}
		else
		{
			// 比較関数でソートを行う
			std::sort(objects.begin() + start, objects.begin() + end, comparator);

			// サイズが3以上なら、中間位置を計測後、
			// 新しくノードを生成する
			auto mid = start + objectSpan / 2;
			m_left = std::make_shared<BVHNode>(objects, start, mid);
			m_right = std::make_shared<BVHNode>(objects, mid, end);
		}
	}

	virtual bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override
	{
		if (!m_bbox.Hit(r, ray_t))
		{
			return false;
		}

		// 各ノードの当たり判定
		bool isHitLeft = m_left->Hit(r, ray_t, rec);
		bool isHitRight = m_right->Hit(r, Interval(ray_t.GetMin(),
			isHitLeft ? rec.m_t : ray_t.GetMax()), rec); // 左に当たった場合はその位置でmaxを制限

		return isHitLeft || isHitRight;
	}

	virtual AABB GetBoundingBox() const override { return m_bbox; }

protected:
	static bool BoxCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b, int axisIndex)
	{
		// 指定軸のintervalを取得
		auto aAxisInterval = a->GetBoundingBox().AxisInterval(axisIndex);
		auto bAxisInterval = b->GetBoundingBox().AxisInterval(axisIndex);

		// 最小になるものを計算
		return aAxisInterval.GetMin() < bAxisInterval.GetMin();
	}

	static bool BoxXCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b)
	{
		return BoxCompare(a, b, 0);
	}

	static bool BoxYCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b)
	{
		return BoxCompare(a, b, 1);
	}

	static bool BoxZCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b)
	{
		return BoxCompare(a, b, 2);
	}

protected:
	std::shared_ptr<Hittable> m_left;
	std::shared_ptr<Hittable> m_right;
	AABB m_bbox;
};
