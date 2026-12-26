#ifndef COUNT_MIN_HPP
#define COUNT_MIN_HPP

#include "find-minimum.hpp"
#include "i-seq-property.hpp"

namespace grebenshchikov
{
  class CountMin: public ISeqProperty
  {
  public:
    CountMin();
    void operator()(long long value) override;
    long long operator()() const override;

  private:
    FindMinimum min_;
    long long count_;
  };
}

#endif
