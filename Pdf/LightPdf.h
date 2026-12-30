#pragma once
#include "Pdf.h"
#include "../Hittable/HittableList.h"
#include "../Util/LightInfo.h"

class LightPdf : public pdf
{
public:
	LightPdf(std::shared_ptr<Hittable> objects, const Vec3& origin);

	double Value(const Vec3& dir) const override;
	Vec3 Generate() const override;
	LightInfo GenerateLightInfo() const;

private:
	const std::shared_ptr<Hittable> m_objects;
	Vec3 m_origin;
};
