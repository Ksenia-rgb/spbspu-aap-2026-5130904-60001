#ifndef I_SEQ_PROPERTY_HPP
#define I_SEQ_PROPERTY_HPP

namespace grebenshchikov
{
  struct ISeqProperty
  {
    virtual ~ISeqProperty();
    virtual void operator()(long long value) = 0;
    virtual long long operator()() const = 0;
  };
}

#endif
