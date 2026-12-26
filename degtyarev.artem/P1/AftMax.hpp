#ifndef AFT_MAX_HPP
#define AFT_MAX_HPP

#include "Max.hpp"
#include <cstddef>

namespace degtyarev
{
  class AftMax
  {
  public:
    AftMax();
    void operator()(int val);
    size_t operator()() const;
  private:
    Max max_;
    size_t cnt_;
  };
}

#endif
