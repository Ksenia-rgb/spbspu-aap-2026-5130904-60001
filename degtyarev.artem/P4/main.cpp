#include "read.hpp"
#include "string.hpp"
#include "variants.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace degtyarev
{
  bool isSpace(char c)
  {
    return std::isspace(static_cast< unsigned char >(c)) != 0;
  }
}

int main()
{
  const char *const str2 = "def ";
  const size_t size2 = std::strlen(str2);
  const size_t alphabet_size = 26;
  char res[alphabet_size + 1] = {};
  degtyarev::String *words = nullptr;
  char *sumstr = nullptr;

  try
  {
    const size_t cnt = degtyarev::readStr(std::cin, words, degtyarev::isSpace);
    if (!std::cin || cnt == 0)
    {
      std::cerr << "Empty input\n";
      delete[] words;
      return 1;
    }

    size_t max_size = 0;
    for (size_t i = 0; i < cnt; ++i)
    {
      max_size = std::max(max_size, words[i].size());
    }
    sumstr = new char[max_size + size2 + 1];
    for (size_t i = 0; i < cnt; ++i)
    {
      const degtyarev::String &str = words[i];
      std::cout << degtyarev::uniTwo(str.cStr(), str2, str.size(), size2, sumstr) << '\n';
      std::cout << degtyarev::shrSym(str.cStr(), str.size(), res) << '\n';
    }
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Memory allocation error: " << e.what() << '\n';
    delete[] words;
    delete[] sumstr;
    return 1;
  }
  delete[] words;
  delete[] sumstr;
  return 0;
}
