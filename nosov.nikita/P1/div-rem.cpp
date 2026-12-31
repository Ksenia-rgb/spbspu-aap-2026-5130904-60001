#include "div-rem.hpp"
#include <cstddef>
#include <stdexcept>

nosov::DivRem::DivRem():
  previous_(0),
  has_pair_(false),
  count_(0)
{}

void nosov::DivRem::operator()(int next)
{
  if (previous_ != 0)
  {
    has_pair_ = true;
    if (previous_ == -1 || next % previous_ == 0)
    {
      ++count_;
    }
  }
  previous_ = next;
}

std::size_t nosov::DivRem::operator()() const
{
  if (!has_pair_)
  {
    throw std::logic_error("Sequence too short to compute div-rem");
  }
  return count_;
}
