#include "CosinePdf.h"
#include "../Util/Utility.h"

CosinePdf::CosinePdf(const Vec3& w)
{
	m_uvw.BuildFromW(w);
}

double CosinePdf::Value(const Vec3& dir) const
{
	auto cosineTheta = Dot(dir.normalized(), m_uvw.w());
	return Max(0.0, cosineTheta / Math::Pi);
}

Vec3 CosinePdf::Generate() const
{
	return m_uvw.Local(RandomCosineDirection());
}
