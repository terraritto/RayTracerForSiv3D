#pragma once
#include "../../Util/AABB.h"
#include "../hittable.h"
#include "../HittableList.h"

class SAHCostNode : public Hittable
{
public:
	SAHCostNode(HittableList& list)
		: SAHCostNode(list.GetObjects())
	{}

	SAHCostNode(std::vector<std::shared_ptr<Hittable>> objects)
	{
		m_bbox = AABB::Empty;

		// 現在の範囲のBBOXのmergeを行う
		for (auto& obj : objects)
		{
			m_bbox = AABB(m_bbox, obj->GetBoundingBox());
		}

		// 最良コストの計算
		double bestCost = TTri * objects.size();

		int bestAxis = -1;  // 分割に最も良い軸 (0:x, 1:y, 2:z)
		int bestSplitIndex = -1;  // 最も良い分割場所
		float rootCost = m_bbox.surfaceArea(); // ノード全体のAABBの表面積

		// 各軸の中心位置でソート
		for (int axis = 0; axis < 3; axis++)
		{
			std::sort(objects.begin(), objects.end(),
				[&](const std::shared_ptr<Hittable>lhs, const std::shared_ptr<Hittable> rhs)
				{
					auto intervalL = lhs->GetBoundingBox().AxisInterval(axis);
					auto intervalR = rhs->GetBoundingBox().AxisInterval(axis);
					double centerL = (intervalL.GetMin() + intervalL.GetMax()) / 2.0;
					double centerR = (intervalR.GetMin() + intervalR.GetMax()) / 2.0;
					return centerL < centerR;
				});


			// area1は空,area2は全体で定義
			std::vector<std::shared_ptr<Hittable>> area1Obj, area2Obj; area2Obj = objects;

			// area1のAABB
			AABB area1AABB = AABB::Empty;

			// 各Areaの表面積のリスト
			std::vector<double> area1SA(objects.size() + 1, std::numeric_limits<double>::infinity()),
				area2SA(objects.size() + 1, std::numeric_limits<double>::infinity());

			// Area1側のAABB表面積を計算
			std::reverse(objects.begin(), objects.end());
			for (int i = 0; i <= objects.size(); i++)
			{
				// 現在のarea1側の表面積を記録
				area1SA[i] = fabs(area1AABB.surfaceArea());
				if (area2Obj.size() > 0)
				{
					auto p = area2Obj.back(); area2Obj.pop_back();
					area1Obj.push_back(p); // 1側に移す
					area1AABB = AABB{ area1AABB, p->GetBoundingBox() }; // merge
				}
			}

			// Area2側のAABB表面積を計算 + SAHを計算
			AABB area2AABB = AABB::Empty;
			for (int i = objects.size(); i >= 0; i--)
			{
				// 後ろから入れてく
				area2SA[i] = fabs(area2AABB.surfaceArea());
				if (area1Obj.size() > area2Obj.size())
				{
					// SAHを計算
					double cost =
						area1SA[i] * area1SA.size() + area2SA[i] * area2SA.size();
					cost *= TTri / rootCost;
					cost += 2 * TAABB;

					// 最良コストが更新された？(= 分割すべき位置はある？)
					if (cost < bestCost)
					{
						bestCost = cost;
						bestAxis = axis;
						bestSplitIndex = i;
					}
				}

				if (area1Obj.size() > 0)
				{
					auto p = area1Obj.back(); area1Obj.pop_back();
					area2Obj.push_back(p); // 2側に移す
					area2AABB = AABB{ area2AABB, p->GetBoundingBox() }; // merge
				}
			}
		}

		if (bestAxis == -1)
		{
			// 根元でObjectを持たせる
			auto hittableList = std::make_shared<HittableList>(objects);
			m_obj = hittableList;
		}
		else
		{
			// bstAxisに基づき、左右分割
			std::sort(objects.begin(), objects.end(),
			[&](const std::shared_ptr<Hittable>lhs, const std::shared_ptr<Hittable> rhs)
			{
				auto intervalL = lhs->GetBoundingBox().AxisInterval(bestAxis);
				auto intervalR = rhs->GetBoundingBox().AxisInterval(bestAxis);
				double centerL = (intervalL.GetMin() + intervalL.GetMax()) / 2.0;
				double centerR = (intervalR.GetMin() + intervalR.GetMax()) / 2.0;
				return centerL < centerR;
			});

			// Objectを左右に分ける
			std::vector<std::shared_ptr<Hittable>> left(objects.begin(), objects.begin() + bestSplitIndex);
			std::vector<std::shared_ptr<Hittable>> right(objects.begin() + bestSplitIndex, objects.end());

			// 新しくノードを生成する
			m_left = std::make_shared<SAHCostNode>(left);
			m_right = std::make_shared<SAHCostNode>(right);
		}
	}

	virtual bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override
	{
		if (!m_bbox.Hit(r, ray_t))
		{
			return false;
		}

		// ない場合は掘りつくしたので、三角形に判定
		if (m_left == nullptr || m_right == nullptr)
		{
			// Triangleに対して判定を行う
			return m_obj->Hit(r, ray_t, rec);
		}

		// まだ掘り尽くしていない場合は判定
		bool isHitLeft = m_left->Hit(r, ray_t, rec);
		bool isHitRight = m_right->Hit(r, Interval(ray_t.GetMin(),
			isHitLeft ? rec.m_t : ray_t.GetMax()), rec); // 左に当たった場合はその位置でmaxを制限

		return isHitLeft || isHitRight;
	}

	virtual AABB GetBoundingBox() const override { return m_bbox; }

protected:
	std::shared_ptr<Hittable> m_left;
	std::shared_ptr<Hittable> m_right;
	std::shared_ptr<Hittable> m_obj;
	AABB m_bbox;

	const double TTri = 1.0;
	const double TAABB = 1.0;
};
