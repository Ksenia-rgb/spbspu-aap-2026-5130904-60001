#include "SubMax.hpp"

#include <stdexcept>

namespace degtyarev
{
  void SubMax::next(int val)
  {
    if (!max_.empty())
    {
      if (max_() < val)
      {
        sub_max_(max_());
      }
      else if (val < max_())
      {
        sub_max_(val);
      }
    }
    max_(val);
  }

  long long SubMax::result() const
  {
    if (sub_max_.empty())
    {
      throw std::logic_error("Sequence too short to compute sub-max");
    }
    return sub_max_();
  }
}
