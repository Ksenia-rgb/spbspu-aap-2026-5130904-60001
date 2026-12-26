#ifndef SUB_MAX_HPP
#define SUB_MAX_HPP

#include "Max.hpp"

namespace degtyarev
{
  class SubMax
  {
  public:
    void operator()(int val);
    int operator()() const;
  private:
    Max max_;
    Max sub_max_;
  };
}

#endif
