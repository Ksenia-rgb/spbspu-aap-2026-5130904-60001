#ifndef SUB_MAX
#define SUB_MAX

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
