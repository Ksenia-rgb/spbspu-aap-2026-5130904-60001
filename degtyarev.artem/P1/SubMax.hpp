#ifndef SUB_MAX_HPP
#define SUB_MAX_HPP

#include "ISeqProperty.hpp"
#include "Max.hpp"

namespace degtyarev
{
  class SubMax: public ISeqProperty
  {
  private:
    void next(int val) override;
    long long result() const override;

    Max max_;
    Max sub_max_;
  };
}

#endif
