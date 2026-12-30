#pragma once
#include <Siv3D.hpp>
#include "../RendererBase.h"

class RendererChecker : public RendererBase
{
public:
	using RendererBase::RendererBase;

protected:
	Vec3 Shoot(const RayT& r, const int depth) override;
	void InitScene() override;
};
