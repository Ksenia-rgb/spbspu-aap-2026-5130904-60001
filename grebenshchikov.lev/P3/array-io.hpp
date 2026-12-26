#ifndef ARRAY_IO_HPP
#define ARRAY_IO_HPP

#include <cstddef>
#include <iosfwd>

namespace grebenshchikov
{
  bool readArray(std::istream &in, int *array, size_t size);
}

#endif
