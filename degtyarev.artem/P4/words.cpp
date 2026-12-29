#include "words.hpp"
#include "string.hpp"

#include <cstddef>
#include <limits>
#include <new>
#include <utility>

namespace degtyarev
{
  String *extend(String *words, size_t &capacity)
  {
    if (capacity > std::numeric_limits< size_t >::max() - capacity)
    {
      throw std::bad_alloc();
    }
    const size_t new_capacity = capacity == 0 ? 1 : capacity + capacity;
    String *const buf = new String[new_capacity];
    for (size_t i = 0; i < capacity; ++i)
    {
      buf[i] = std::move(words[i]);
    }
    capacity = new_capacity;
    return buf;
  }
}
