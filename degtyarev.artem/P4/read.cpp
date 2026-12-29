#include "read.hpp"
#include "string.hpp"
#include "words.hpp"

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
      str.pushBack(current);
    }
    if (in.eof() && !in.bad() && str.size() != 0)
    {
      in.clear(std::ios::eofbit);
    }
    return in;
  }

  size_t readStr(std::istream &in, String *&words, bool (*is_separator)(char))
  {
    size_t cnt = 0;
    size_t capacity = 0;
    bool new_word = true;
    char current = '\0';
    String *res = nullptr;
    try
    {
      while (in.get(current) && current != '\n')
      {
        if (is_separator(current))
        {
          new_word = true;
          continue;
        }
        if (new_word)
        {
          if (cnt == capacity)
          {
            String *const buf = extend(res, capacity);
            delete[] res;
            res = buf;
          }
          ++cnt;
          new_word = false;
        }
        res[cnt - 1].pushBack(current);
      }
      if (in.eof() && !in.bad() && cnt != 0)
      {
        in.clear(std::ios::eofbit);
      }
    }
    catch (...)
    {
      delete[] res;
      throw;
    }
    words = res;
    return cnt;
  }
}
