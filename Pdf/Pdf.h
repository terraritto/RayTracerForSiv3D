#pragma once
#include <Siv3D.hpp>
#include "../Util/LightInfo.h"

class pdf
{
public:
	virtual double Value(const Vec3& dir) const = 0;
	virtual Vec3 Generate() const = 0;
}; 
