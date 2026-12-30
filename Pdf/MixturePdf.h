#pragma once
#include "Pdf.h"

class MixturePdf : public pdf
{
public:
	MixturePdf(std::shared_ptr<pdf> p0, std::shared_ptr<pdf> p1);

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;

private:
	std::array<std::shared_ptr<pdf>, 2> m_pdf;
};
