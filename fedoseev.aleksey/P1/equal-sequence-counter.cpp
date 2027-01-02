#include "equal-sequence-counter.hpp"

fedoseev::EqualSequenceCounter::EqualSequenceCounter():
  previous_(0),
  count_(0),
  result_(0)
{}

void fedoseev::EqualSequenceCounter::next(int value)
{
  if (count_ != 0 && previous_ == value)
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

size_t fedoseev::EqualSequenceCounter::result() const
{
  return result_;
}
