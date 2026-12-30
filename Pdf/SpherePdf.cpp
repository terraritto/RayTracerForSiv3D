#include "SpherePdf.h"

double SpherePdf::Value(const Vec3& dir) const
{
    return 1.0 / (4.0 * Math::Pi);
}

Vec3 SpherePdf::Generate() const
{
    return RandomVec3().normalized();
}
