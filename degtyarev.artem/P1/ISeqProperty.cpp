#include "ISeqProperty.hpp"

namespace degtyarev
{
  void ISeqProperty::operator()(int val)
  {
    next(val);
  }

  long long ISeqProperty::operator()() const
  {
    return result();
  }
}
