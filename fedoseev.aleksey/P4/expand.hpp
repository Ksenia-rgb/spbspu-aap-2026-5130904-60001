#ifndef EXPAND_HPP
#define EXPAND_HPP

#include <cstddef>
#include "ascii-string.hpp"

namespace fedoseev
{
  char* expand(const char* str, size_t new_size);
  void destroyWords(AsciiString* words, size_t count) noexcept;
  void appendWord(AsciiString*& words, size_t& count, AsciiString&& word);
}

#endif
