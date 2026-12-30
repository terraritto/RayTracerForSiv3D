#include "Utility.h"

Vec3 RandomOnHemisphere(const Vec3& normal)
{
	Vec3 unit = RandomVec3();
	if (Dot(unit, normal) > 0.0)
	{
		return unit;
	}

	return -unit;
}

Vec3 RandomCosineDirection()
{
	auto r1 = Random();
	auto r2 = Random();
	auto phi = 2 * Math::Pi * r1;

	auto x = Cos(phi) * Sqrt(r2);
	auto y = Sin(phi) * Sqrt(r2);
	auto z = Sqrt(1.0 - r2);

	return Vec3(x, y, z);
}

Vec3 GGXHalfVecSample(float alpha)
{
	auto r1 = Random();
	auto r2 = Random();
	auto phi = 2.0 * Math::Pi * r1;
	auto theta = Math::Atan(alpha * Sqrt(r2) / Sqrt(Max(1.0 - r2, 0.0)));

	auto x = Cos(phi) * Sin(theta);
	auto y = Cos(theta);
	auto z = Sin(phi) * Sin(theta);

	return Vec3(x, z, y);
}

bool NearZero(Vec3 v)
{
	auto s = 1e-8;
	return (fabs(v.x < s) && fabs(v.y < s) && fabs(v.z < s));
}

Vec3 Reflect(const Vec3& v, const Vec3& n)
{
	return v - 2 * Dot(v, n) * n;
}

Vec3 Refract(const Vec3& v, const Vec3& n, double etaiOberEtat)
{
	auto cosTheta = Min(Dot(-v, n), 1.0);
	Vec3 rOutPerp = etaiOberEtat * (v + cosTheta * n);
	Vec3 rOutParallel = -Sqrt(Abs(1.0 - rOutPerp.lengthSq())) * n;

	return rOutPerp + rOutParallel;
}
