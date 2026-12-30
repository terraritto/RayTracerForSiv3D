#pragma once
#include <Siv3D.hpp>

class ITexture
{
public:
	virtual Vec3 GetValue(Vec2 uv, const Vec3& p) const = 0;
};
