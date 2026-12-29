#ifndef READ_HPP
#define READ_HPP

#include "string.hpp"

#include <cstddef>
#include <iosfwd>

namespace degtyarev
{
  size_t readStr(char *&str);
  std::istream &readStr(std::istream &in, String &str);
}

#endif
