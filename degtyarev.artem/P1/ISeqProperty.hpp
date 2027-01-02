#ifndef ISEQ_PROPERTY_HPP
#define ISEQ_PROPERTY_HPP

namespace degtyarev
{
  class ISeqProperty
  {
  public:
    void operator()(int val);
    long long operator()() const;
    virtual ~ISeqProperty() = default;
  private:
    virtual void next(int val) = 0;
    virtual long long result() const = 0;
  };
}

#endif
