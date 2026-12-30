#include "NoiseTexture.h"

Vec3 NoiseTexture::GetValue(Vec2 uv, const Vec3& p) const
{
	// [-1,1]->[0,2]->[0,1]のよくある変換
	return Vec3::One() * 0.5 * (1.0 + Sin(m_scale * p.z + 10 * m_noise.Turb(p, 7)));
}
