#include "read.hpp"
#include "string.hpp"

#include <cstddef>
#include <iostream>
#include <istream>

namespace degtyarev
{
  size_t readStr(char *&str)
  {
    String buf;
    readStr(std::cin, buf);
    str = new char[buf.size() + 1];
    for (size_t i = 0; i <= buf.size(); ++i)
    {
      str[i] = buf.data()[i];
    }
    return buf.size();
  }

  std::istream &readStr(std::istream &in, String &str)
  {
    str.erase(0, str.size());
    char current = '\0';
    while (in.get(current) && current != '\n')
    {
      str.insert(str.size(), current);
    }
    if (in.eof() && !in.bad() && str.size() != 0)
    {
      in.clear(std::ios::eofbit);
    }
    return in;
  }
}
