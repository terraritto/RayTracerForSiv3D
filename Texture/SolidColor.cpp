#include "SolidColor.h"

Vec3 SolidColor::GetValue(Vec2 uv, const Vec3& p) const
{
    return m_albedo;
}
