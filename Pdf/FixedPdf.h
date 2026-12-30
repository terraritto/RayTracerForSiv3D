#pragma once
#include "Pdf.h"

class FixedPdf : public pdf
{
public:
	FixedPdf(const float pdf, const Vec3 dir);

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;

	void SetFixed(const float pdf) { m_pdf = pdf; }
	void SetDir(const Vec3 dir) { m_dir = dir; }

private:
	float m_pdf;
	Vec3 m_dir;
};
