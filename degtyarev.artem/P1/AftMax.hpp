#ifndef AFT_MAX_HPP
#define AFT_MAX_HPP

#include "ISeqProperty.hpp"
#include "Max.hpp"

namespace degtyarev
{
  class AftMax: public ISeqProperty
  {
  public:
    AftMax();
  private:
    void next(int val) override;
    long long result() const override;

    Max max_;
    long long cnt_;
  };
}

#endif
