#pragma once
#include <Siv3D.hpp>
#include "../Util/RayT.h"
#include "../Hittable/hittable.h"
#include "../Pdf/Pdf.h"

struct HitRecord;

struct ScatterRecord
{
	Vec3 m_attenuation;
	std::shared_ptr<pdf> m_pdf;
	bool m_isSkipPdf;
	RayT m_skipPdfRay;
};

class Mat
{
public:
	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const;
	virtual Vec3 Emitted(const RayT& r_in, const HitRecord& rec, const Vec2& uv, const Vec3& p) const;
	virtual Vec3 SimpleEmitted() const;
	virtual double ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const;
	virtual Vec3 Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const;
	virtual bool IsLight() const { return false; }
};
