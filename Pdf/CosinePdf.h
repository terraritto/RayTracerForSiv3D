#pragma once
#include "Pdf.h"
#include "../Util/ONB.h"

class CosinePdf : public pdf
{
public:
	CosinePdf(const Vec3& w);

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;

private:
	ONB m_uvw;
};
