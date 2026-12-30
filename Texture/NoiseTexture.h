#pragma once
#include "TextureBase.h"
#include "../Noise/Perlin.h"

class NoiseTexture : public ITexture
{
public:
	NoiseTexture() : m_scale(1.0) {};
	NoiseTexture(double scale) : m_scale(scale){}

	Vec3 GetValue(Vec2 uv, const Vec3& p) const override;

protected:
	Perlin m_noise;
	double m_scale;
};
