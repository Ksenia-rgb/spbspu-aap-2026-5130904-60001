#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include <cstddef>
#include <iosfwd>
#include "ascii-string.hpp"

namespace fedoseev
{
  std::istream& readLine(std::istream& input, AsciiString& str);
  std::istream& readLine(std::istream& input, AsciiString*& words, size_t& count,
      bool (*isDelimiter)(char));
}

#endif
