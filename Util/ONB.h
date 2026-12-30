#pragma once
#include <Siv3D.hpp>

class ONB
{
public:
	ONB() = default;

	Vec3 operator[](int i) const { return m_axis[i]; }
	Vec3& operator[](int i) { return m_axis[i]; }

	Vec3 u() const { return m_axis[0]; }
	Vec3 v() const { return m_axis[1]; }
	Vec3 w() const { return m_axis[2]; }

	Vec3 Local(double a, double b, double c) const
	{
		return a * u() + b * v() + c * w();
	}

	Vec3 Local(const Vec3& a) const
	{
		return a.x * u() + a.y * v() + a.z * w();
	}

	void BuildFromW(const Vec3& w)
	{
		Vec3 unitW = w.normalized();
		Vec3 a = (abs(unitW.x) > 0.9) ? Vec3(0, 1, 0) : Vec3(1, 0, 0);
		Vec3 v = Cross(unitW, a).normalized();
		Vec3 u = Cross(unitW, v);

		m_axis[0] = u;
		m_axis[1] = v;
		m_axis[2] = unitW;
	}

protected:
	Vec3 m_axis[3];
};
