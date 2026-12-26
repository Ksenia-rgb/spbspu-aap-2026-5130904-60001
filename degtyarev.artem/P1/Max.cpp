#include "Max.hpp"

#include <stdexcept>

namespace degtyarev
{
  Max::Max():
    max_(0),
    has_max_(false)
  {}

  void Max::operator()(int val)
  {
    if (!has_max_ || max_ < val)
    {
      max_ = val;
      has_max_ = true;
    }
  }

  int Max::operator()() const
  {
    if (!has_max_)
    {
      throw std::logic_error("Sequence too short to compute max");
    }
    return max_;
  }

  bool Max::empty() const
  {
    return !has_max_;
  }
}
