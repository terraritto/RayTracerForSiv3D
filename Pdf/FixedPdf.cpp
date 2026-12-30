#include "FixedPdf.h"

FixedPdf::FixedPdf(const float pdf, const Vec3 dir)
	: m_pdf(pdf)
	, m_dir(dir)
{
}

double FixedPdf::Value(const Vec3& dir) const
{
    return m_pdf;
}

Vec3 FixedPdf::Generate() const
{
	return m_dir;
}
