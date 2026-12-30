#include "Interval.h"

const Interval Interval::Empty = Interval(+std::numeric_limits<double>::infinity(), -std::numeric_limits<double>::infinity());
const Interval Interval::Universe = Interval(-std::numeric_limits<double>::infinity(), +std::numeric_limits<double>::infinity());

Interval operator+(const Interval& ival, double displacement)
{
	return Interval{ival.GetMin() + displacement, ival.GetMax() + displacement};
}

Interval operator+(double displacement, const Interval& ival)
{
    return ival + displacement;
}
