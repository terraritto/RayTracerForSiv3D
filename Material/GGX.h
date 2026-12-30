#pragma once
#include <Siv3D.hpp>
#include "Material.h"

class GGX : public Mat
{
public:
	GGX(const Vec3& albedo, const Vec3& f0, const float roughness) : m_albedo(albedo), m_f0(f0), m_alpha(roughness * roughness) {}

	virtual bool Scatter(const RayT& r_in, const HitRecord& rec, ScatterRecord& sRec) const override;
	double ScatteringPdf(const RayT& r_in, const HitRecord& rec, const RayT& scattered) const override;
	virtual Vec3 Evaluate(const HitRecord& rec, const Vec3& wo, const Vec3& wi, float* pdf, Vec3* dir) const override;

	const float GetAlpha() const { return m_alpha; }

protected:
	Vec3 Fresnel(const float im) const;

	float G2Term(const Vec3& o, const Vec3& i, const Vec3& n) const;
	float G2Heitz(const Vec3& o, const Vec3& i, const Vec3& n) const;
	float Lambda(const Vec3& v, const Vec3& n) const;
	float G1Term(const Vec3& v, const Vec3& n) const;

	float DTerm(const Vec3& m, const Vec3& n) const;

protected:
	Vec3 m_albedo;
	Vec3 m_f0;
	float m_alpha;
	float m_pdfValue;
};
