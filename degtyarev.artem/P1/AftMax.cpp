#include "AftMax.hpp"

#include <stdexcept>

namespace degtyarev
{
  AftMax::AftMax():
    cnt_(0)
  {}

  void AftMax::next(int val)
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

  long long AftMax::result() const
  {
    if (max_.empty())
    {
      throw std::logic_error("Sequence too short to compute aft-max");
    }
    return cnt_;
  }
}
