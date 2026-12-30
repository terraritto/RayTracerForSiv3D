#pragma once
#include "Pdf.h"
#include "../Hittable/HittableList.h"

class HittablePdf : public pdf
{
public:
	HittablePdf(std::shared_ptr<Hittable> objects, const Vec3& origin);

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;

private:
	const std::shared_ptr<Hittable> m_objects;
	Vec3 m_origin;
};
