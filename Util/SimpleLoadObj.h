#pragma once
#include <Siv3D.hpp>

class SimpleLoadObj
{
public:
	SimpleLoadObj(String fileName);

protected:
	void LoadFile();

public:
	Array<Vec3> m_vertices;
	Array<Vector3D<int>> m_indices;

protected:
	String m_fileName;
};
