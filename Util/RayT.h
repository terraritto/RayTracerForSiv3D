#pragma once
#include <Siv3D.hpp>

struct RayT
{
	RayT() = default;

	RayT(const Vec3& origin, const Vec3& dir)
		: m_time(0.0)
		, m_ray{ origin, dir }
	{}

	RayT(const Vec3& origin, const Vec3& dir, const double time)
		: m_time(time)
		, m_ray{ origin, dir }
	{}

	RayT(const Ray& ray)
		: m_time(0.0)
		, m_ray(ray)
	{}

	RayT(const Ray& ray, const double time)
		: m_time(time)
		, m_ray(ray)
	{}

	double m_time;
	Ray m_ray;
};
