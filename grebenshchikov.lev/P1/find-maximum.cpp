#include "find-maximum.hpp"
#include <limits>

grebenshchikov::FindMaximum::FindMaximum():
  max_(std::numeric_limits< long long >::min())
{}

void grebenshchikov::FindMaximum::operator()(long long value)
{
  if (value > max_)
  {
    max_ = value;
  }
}

long long grebenshchikov::FindMaximum::operator()() const
{
  return max_;
}
