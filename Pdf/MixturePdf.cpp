#include "MixturePdf.h"

MixturePdf::MixturePdf(std::shared_ptr<pdf> p0, std::shared_ptr<pdf> p1)
{
	m_pdf[0] = p0; m_pdf[1] = p1;
}

double MixturePdf::Value(const Vec3& dir) const
{
	return 0.5 * m_pdf[0]->Value(dir) + 0.5 * m_pdf[1]->Value(dir);
}

Vec3 MixturePdf::Generate() const
{
	return Random() < 0.5 ? m_pdf[0]->Generate() : m_pdf[1]->Generate();
}
