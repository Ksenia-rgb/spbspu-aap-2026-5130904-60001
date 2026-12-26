#include "AftMax.hpp"

#include <cstddef>
#include <stdexcept>

namespace degtyarev
{
  AftMax::AftMax():
    cnt_(0)
  {}

  void AftMax::operator()(int val)
  {
    if (max_.empty() || max_() < val)
    {
      cnt_ = 0;
    }
    else
    {
      ++cnt_;
    }
    max_(val);
  }

  size_t AftMax::operator()() const
  {
    if (max_.empty())
    {
      throw std::logic_error("Sequence too short to compute aft-max");
    }
    return cnt_;
  }
}
