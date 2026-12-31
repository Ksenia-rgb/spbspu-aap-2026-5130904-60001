#ifndef MONOTONIC_SEQUENCE_COUNTER_HPP
#define MONOTONIC_SEQUENCE_COUNTER_HPP

#include "iseq-property.hpp"

namespace fedoseev
{
  class MonotonicSequenceCounter: public ISeqProperty
  {
  public:
    MonotonicSequenceCounter();

  private:
    int previous_;
    size_t count_;
    size_t result_;

    void next(int value) override;
    size_t result() const override;
  };
}

#endif
