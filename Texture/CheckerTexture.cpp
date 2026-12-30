#include "CheckerTexture.h"
#include "SolidColor.h"

CheckerTexture::CheckerTexture(double scale, std::shared_ptr<ITexture> even, std::shared_ptr<ITexture> odd)
	: m_invScale(1.0 / scale)
	, m_even(even)
	, m_odd(odd)
{
}

CheckerTexture::CheckerTexture(double scale, const Vec3& c1, const Vec3& c2)
	: m_invScale(1.0 / scale)
	, m_even(std::make_shared<SolidColor>(c1))
	, m_odd(std::make_shared<SolidColor>(c2))
{
}

Vec3 CheckerTexture::GetValue(Vec2 uv, const Vec3& p) const
{
	auto xInteger = static_cast<int>(Floor(m_invScale * p.x));
	auto yInteger = static_cast<int>(Floor(m_invScale * p.y));
	auto zInteger = static_cast<int>(Floor(m_invScale * p.z));

	bool isEven = (xInteger + yInteger + zInteger) % 2 == 0;
	return isEven ? m_even->GetValue(uv, p) : m_odd->GetValue(uv, p);
}
