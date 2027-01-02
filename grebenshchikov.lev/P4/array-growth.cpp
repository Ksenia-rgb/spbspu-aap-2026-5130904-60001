#include "array-growth.hpp"
#include <cstddef>
#include <cstring>
#include <limits>
#include <new>
#include <utility>
#include "string.hpp"

namespace grebenshchikov
{
  static size_t getNextCapacity(size_t capacity);
}

size_t grebenshchikov::getNextCapacity(size_t capacity)
{
  constexpr size_t growth_factor = 2;
  if (capacity > std::numeric_limits< size_t >::max() / growth_factor)
  {
    throw std::bad_alloc();
  }
  return capacity == 0 ? initial_capacity : capacity * growth_factor;
}

void grebenshchikov::String::extend()
{
  const size_t new_capacity = getNextCapacity(capacity_);
  char *const new_str = new char[new_capacity];
  std::memcpy(new_str, cStr(), size_ + 1);
  delete[] str_;
  str_ = new_str;
  capacity_ = new_capacity;
}

void grebenshchikov::extendWords(String *&words, size_t &capacity)
{
  const size_t new_capacity = getNextCapacity(capacity);
  String *const new_words = new String[new_capacity];
  for (size_t i = 0; i < capacity; ++i)
  {
    new_words[i] = std::move(words[i]);
  }
  delete[] words;
  words = new_words;
  capacity = new_capacity;
}
