#pragma once
#include "TextureBase.h"

class SolidColor : public ITexture
{
public:
	SolidColor(const Vec3& albedo) : m_albedo(albedo) {}

	Vec3 GetValue(Vec2 uv, const Vec3& p) const override;

protected:
	Vec3 m_albedo;
};
