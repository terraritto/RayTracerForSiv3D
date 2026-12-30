#pragma once
#include <Siv3D.hpp>

Vec3 RandomOnHemisphere(const Vec3& normal);

Vec3 RandomCosineDirection();

Vec3 GGXHalfVecSample(float alpha);

bool NearZero(Vec3 v);

Vec3 Reflect(const Vec3& v, const Vec3& n);

Vec3 Refract(const Vec3& v, const Vec3& n, double etaiOberEtat);
