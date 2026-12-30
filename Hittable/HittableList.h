#pragma once
#include "hittable.h"

class HittableList : public Hittable
{
public:
	HittableList() = default;
	HittableList(std::shared_ptr<Hittable> obj) { Add(obj); }
	HittableList(std::vector<std::shared_ptr<Hittable>> obj)
	{
		for (auto o : obj) { Add(o);}
	}

	void Clear() { m_objects.clear(); }

	void Add(std::shared_ptr<Hittable> m_object)
	{
		m_objects.push_back(m_object);

		// AABBの最大/最小を更新
		m_bbox = AABB{ m_bbox, m_object->GetBoundingBox() };
	}

	bool Hit(const RayT& r, Interval ray_t, HitRecord& rec) const override
	{
		HitRecord temp;
		bool hitAnything = false;
		auto closestSofar = ray_t.GetMax();

		for (const auto& obj : m_objects)
		{
			if (obj->Hit(r, Interval(ray_t.GetMin(), closestSofar), temp))
			{
				hitAnything = true;
				closestSofar = temp.m_t;
				rec = temp;
			}
		}

		return hitAnything;
	}

	virtual AABB GetBoundingBox() const override
	{
		return m_bbox;
	}

	virtual double PdfValue(const Vec3& origin, const Vec3& direction) const override
	{
		auto weight = 1.0 / m_objects.size();
		auto sum = 0.0;

		for (const auto& object : m_objects)
		{
			sum += weight * object->PdfValue(origin, direction);
		}

		return sum;
	}

	virtual Vec3 Random(const Vec3& origin) const override
	{
		auto size = static_cast<int>(m_objects.size());
		auto index = s3d::Random(0, size - 1);
		return m_objects[index]->Random(origin);
	}

	virtual LightInfo RandomLight(const Vec3& origin) const override
	{
		auto size = static_cast<int>(m_objects.size());
		auto index = s3d::Random(0, size - 1);
		LightInfo info = m_objects[index]->RandomLight(origin);
		info.m_pdf /= size; // size分のLightのpdfをここで計上しておく
		return info;
	}

	std::vector<std::shared_ptr<Hittable>> GetObjects() const { return m_objects; }

protected:
	std::vector<std::shared_ptr<Hittable>> m_objects;
	AABB m_bbox;
};
