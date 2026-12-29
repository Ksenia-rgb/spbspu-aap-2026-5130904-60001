#include "read.hpp"
#include "string.hpp"
#include "variants.hpp"

#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

int main()
{
  const char *const str2 = "def ";
  const size_t size2 = std::strlen(str2);
  const size_t alphabet_size = 26;
  char res[alphabet_size + 1] = {};

  try
  {
    degtyarev::String str;
    if (!degtyarev::readStr(std::cin, str) || str.size() == 0)
    {
      std::cerr << "Empty input\n";
      return 1;
    }

    char *const sumstr = new char[str.size() + size2 + 1];
    std::cout << degtyarev::uniTwo(str.cStr(), str2, str.size(), size2, sumstr) << '\n';
    delete[] sumstr;
    std::cout << degtyarev::shrSym(str.cStr(), str.size(), res) << '\n';
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Memory allocation error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
