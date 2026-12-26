#include "array-io.hpp"
#include <cstddef>
#include <istream>

bool grebenshchikov::readArray(std::istream &in, int *const array, size_t size)
{
  for (size_t i = 0; i < size; ++i)
  {
    if (!(in >> array[i]))
    {
      return false;
    }
  }
  return true;
}
