#include "HittablePdf.h"

HittablePdf::HittablePdf(std::shared_ptr<Hittable> objects, const Vec3& origin)
	: m_objects(objects)
	, m_origin(origin)
{
}

double HittablePdf::Value(const Vec3& dir) const
{
    return m_objects->PdfValue(m_origin, dir);
}

Vec3 HittablePdf::Generate() const
{
    return m_objects->Random(m_origin);
}
