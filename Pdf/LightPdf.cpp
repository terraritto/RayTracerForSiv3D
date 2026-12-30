#include "LightPdf.h"

LightPdf::LightPdf(std::shared_ptr<Hittable> objects, const Vec3& origin)
	: m_objects(objects)
	, m_origin(origin)
{
}

double LightPdf::Value(const Vec3& dir) const
{
	return m_objects->PdfValue(m_origin, dir);
}

Vec3 LightPdf::Generate() const
{
	return m_objects->Random(m_origin);
}

LightInfo LightPdf::GenerateLightInfo() const
{
	return m_objects->RandomLight(m_origin);
}


