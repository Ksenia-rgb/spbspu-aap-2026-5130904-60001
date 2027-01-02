#include "count-min.hpp"

grebenshchikov::CountMin::CountMin():
  count_(0)
{}

void grebenshchikov::CountMin::operator()(long long value)
{
  if (value < min_())
  {
    count_ = 1;
  }
  else if (value == min_())
  {
    ++count_;
  }
  min_(value);
}

long long grebenshchikov::CountMin::operator()() const
{
  return count_;
}
