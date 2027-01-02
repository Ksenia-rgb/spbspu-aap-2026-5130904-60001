#include "find-sub-max.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>

grebenshchikov::FindSubMax::FindSubMax():
  sub_max_(std::numeric_limits< long long >::min()),
  count_(0)
{}

void grebenshchikov::FindSubMax::operator()(long long value)
{
  if (value >= max_())
  {
    sub_max_ = max_();
  }
  else if (value > sub_max_)
  {
    sub_max_ = value;
  }
  max_(value);
  ++count_;
}

long long grebenshchikov::FindSubMax::operator()() const
{
  constexpr size_t min_length = 2;
  if (count_ < min_length)
  {
    throw std::logic_error("Sequence too short\n");
  }
  return sub_max_;
}
