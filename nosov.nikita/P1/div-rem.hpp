#ifndef DIV_REM_HPP
#define DIV_REM_HPP

#include <cstddef>
#include "seq-property.hpp"

namespace nosov
{
  struct DivRem: ISeqProperty
  {
    DivRem();
    void operator()(int next) override;
    std::size_t operator()() const override;

  private:
    int previous_;
    bool has_pair_;
    std::size_t count_;
  };
}

#endif
