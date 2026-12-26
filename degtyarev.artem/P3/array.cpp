#include "array.hpp"

#include <cstddef>
#include <istream>

namespace degtyarev
{
  bool readArray(std::istream &in, int *arr, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      if (!(in >> arr[i]))
      {
        return false;
      }
    }
    return true;
  }
}
