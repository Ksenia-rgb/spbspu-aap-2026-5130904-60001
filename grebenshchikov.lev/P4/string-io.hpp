#ifndef STRING_IO_HPP
#define STRING_IO_HPP

#include <cstddef>
#include <iosfwd>

namespace grebenshchikov
{
  class String;

  bool isSpace(char ch);
  size_t readStr(std::istream &in, String *&words, bool (*is_separator)(char));
  char *readStr(std::istream &in, size_t &size);
  std::istream &readStr(std::istream &in, String &str);
}

#endif
