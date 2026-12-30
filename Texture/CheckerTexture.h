#pragma once
#include "TextureBase.h"

class CheckerTexture : public ITexture
{
public:
	CheckerTexture(double scale, std::shared_ptr<ITexture> even, std::shared_ptr<ITexture> odd);
	CheckerTexture(double scale, const Vec3& c1, const Vec3& c2);

	Vec3 GetValue(Vec2 uv, const Vec3& p) const override;

protected:
	double m_invScale;
	std::shared_ptr<ITexture> m_even, m_odd;
};
