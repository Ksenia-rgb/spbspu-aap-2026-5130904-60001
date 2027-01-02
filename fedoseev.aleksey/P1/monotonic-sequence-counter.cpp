#include "monotonic-sequence-counter.hpp"

fedoseev::MonotonicSequenceCounter::MonotonicSequenceCounter():
  previous_(0),
  count_(0),
  result_(0)
{}

void fedoseev::MonotonicSequenceCounter::next(int value)
{
  if (count_ != 0 && value >= previous_)
  {
    ++count_;
  }
  else
  {
    count_ = 1;
  }
  if (count_ > result_)
  {
    result_ = count_;
  }
  previous_ = value;
}

size_t fedoseev::MonotonicSequenceCounter::result() const
{
  return result_;
}
