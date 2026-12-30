#pragma once
#include <numeric>

class Interval
{
public:
	Interval()
		: m_min(std::numeric_limits<double>::infinity())
		, m_max(-std::numeric_limits<double>::infinity())
	{}

	Interval(double minValue, double maxValue)
		: m_min(minValue)
		, m_max(maxValue)
	{}

	Interval(const Interval& a, const Interval& b)
	{
		m_min = a.m_min <= b.m_min ? a.m_min : b.m_min;
		m_max = a.m_max >= b.m_max ? a.m_max : b.m_max;
	}

	// delta分拡張したintervalを生成
	Interval Expand(double delta)
	{
		auto padding = delta / 2.0;
		return Interval{ m_min - padding, m_max + padding };
	}

	double Size() const { return m_max - m_min; }

	bool Contains(double x) const { return m_min <= x && x <= m_max; }

	bool Surrounds(double x) const { return m_min < x && x < m_max; }

	double GetMax() const { return m_max; }
	double GetMin() const { return m_min; }
	void SetMax(const double max) { m_max = max; }
	void SetMin(const double min) { m_min = min; }

	static const Interval Empty, Universe;

protected:
	double m_min, m_max;
};

Interval operator+(const Interval& ival, double displacement);
Interval operator+(double displacement, const Interval& ival);
