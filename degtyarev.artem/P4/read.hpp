#ifndef READ_HPP
#define READ_HPP

#include <cstddef>
#include <iosfwd>

#include "string.hpp"

namespace degtyarev
{
  size_t readStr(char *&str);
  std::istream &readStr(std::istream &in, String &str);
  size_t readStr(std::istream &in, String *&words, bool (*is_separator)(char));
}

#endif
