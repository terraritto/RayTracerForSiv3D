#pragma once
#include "HittableList.h"
#include "../Util/SimpleLoadObj.h"
#include "TriangleObject.h"

class MyModelObject : public HittableList
{
public:
	using HittableList::HittableList;

	void SetScale(double scale)
	{
		m_scale = scale;
	}

	void Initialize(String pathName, std::shared_ptr<Mat> mat)
	{
		SimpleLoadObj obj{ pathName };

		for (auto index : obj.m_indices)
		{
			int objSize = obj.m_vertices.size();
			Vec3 x = obj.m_vertices[index.x >= 0 ? index.x - 1 : objSize + index.x] * m_scale;
			Vec3 y = obj.m_vertices[index.y >= 0 ? index.y - 1 : objSize + index.y] * m_scale;
			Vec3 z = obj.m_vertices[index.z >= 0 ? index.z - 1 : objSize + index.z] * m_scale;
			auto triangle = std::make_shared<TriangleObject>(x, y, z, mat);
			Add(triangle);
		}
	}

private:
	double m_scale = 1.0;
};
