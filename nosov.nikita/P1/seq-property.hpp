#ifndef SEQ_PROPERTY_HPP
#define SEQ_PROPERTY_HPP

#include <cstddef>

namespace nosov
{
  struct ISeqProperty
  {
    virtual ~ISeqProperty();
    virtual void operator()(int next) = 0;
    virtual std::size_t operator()() const = 0;
  };
}

#endif
