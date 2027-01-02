#ifndef ARRAY_GROWTH_HPP
#define ARRAY_GROWTH_HPP

#include <cstddef>

namespace grebenshchikov
{
  class String;

  constexpr size_t initial_capacity = 16;

  void extendWords(String *&words, size_t &capacity);
}

#endif
