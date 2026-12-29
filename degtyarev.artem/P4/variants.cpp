#include "variants.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>

namespace degtyarev
{
  char *uniTwo(const char *str, const char *str2, size_t size, size_t size2, char *sumstr) noexcept
  {
    size_t cnt = 0;
    const size_t min_size = std::min(size, size2);
    for (size_t i = 0; i < min_size; ++i)
    {
      sumstr[cnt++] = str[i];
      sumstr[cnt++] = str2[i];
    }
    for (size_t i = min_size; i < size; ++i)
    {
      sumstr[cnt++] = str[i];
    }
    for (size_t i = min_size; i < size2; ++i)
    {
      sumstr[cnt++] = str2[i];
    }
    sumstr[cnt] = '\0';
    return sumstr;
  }

  char *shrSym(const char *str, size_t size, char *res) noexcept
  {
    size_t cnt = 0;
    for (char c = 'a'; c <= 'z'; ++c)
    {
      int flag = 0;
      for (size_t i = 0; i < size; ++i)
      {
        if (std::tolower(static_cast< unsigned char >(str[i])) == c)
        {
          ++flag;
          break;
        }
      }
      if (flag == 0)
      {
        res[cnt++] = c;
      }
    }
    res[cnt] = '\0';
    return res;
  }
}
