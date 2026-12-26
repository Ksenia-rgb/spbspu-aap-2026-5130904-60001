#ifndef FIND_SUB_MAX_HPP
#define FIND_SUB_MAX_HPP

#include <cstddef>
#include "find-maximum.hpp"
#include "i-seq-property.hpp"

namespace grebenshchikov
{
  class FindSubMax: public ISeqProperty
  {
  public:
    FindSubMax();
    void operator()(long long value) override;
    long long operator()() const override;

  private:
    FindMaximum max_;
    long long sub_max_;
    size_t count_;
  };
}

#endif
