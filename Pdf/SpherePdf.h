#pragma once
#include "Pdf.h"

class SpherePdf : public pdf
{
public:
	SpherePdf() = default;

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;
};
