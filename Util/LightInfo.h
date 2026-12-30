#pragma once
#include <Siv3D.hpp>

struct LightInfo
{
	float m_distance;
	Vec3 m_normal;
	Vec3 m_position;
	Vec3 m_le;
	double m_pdf;
};
