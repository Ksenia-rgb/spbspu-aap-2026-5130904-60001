#ifndef PTH_TRP_HPP
#define PTH_TRP_HPP

#include <cstddef>
#include "seq-property.hpp"

namespace nosov
{
  struct PthTrp: ISeqProperty
  {
    PthTrp();
    void operator()(int rd) override;
    std::size_t operator()() const override;

  private:
    int st_;
    int nd_;
    std::size_t count_;
    bool overflow_;
  };
}

#endif
