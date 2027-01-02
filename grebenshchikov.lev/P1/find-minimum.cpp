#include "find-minimum.hpp"
#include <limits>

grebenshchikov::FindMinimum::FindMinimum():
  min_(std::numeric_limits< long long >::max())
{}

void grebenshchikov::FindMinimum::operator()(long long value)
{
  if (value < min_)
  {
    min_ = value;
  }
}

long long grebenshchikov::FindMinimum::operator()() const
{
  return min_;
}
