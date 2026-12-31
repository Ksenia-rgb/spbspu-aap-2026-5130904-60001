#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <new>
#include "expand.hpp"
#include "read-line.hpp"
#include "variants.hpp"

namespace
{
  bool isSpace(char symbol)
  {
    return std::isspace(static_cast< unsigned char >(symbol)) != 0;
  }
}

int main()
{
  const size_t alphabet_size = 26;
  const char* const str2 = "def_";
  const size_t length2 = std::strlen(str2);

  fedoseev::AsciiString* words = nullptr;
  size_t count = 0;
  try
  {
    if (!fedoseev::readLine(std::cin, words, count, isSpace))
    {
      std::cerr << "No input\n";
      return 1;
    }
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "Memory allocation error\n";
    fedoseev::destroyWords(words, count);
    return 1;
  }

  for (size_t i = 0; i < count; ++i)
  {
    const size_t length1 = words[i].size();
    char* const result1 = static_cast< char* >(std::malloc(length1 + length2 + 1));
    if (!result1)
    {
      std::cerr << "Memory allocation error\n";
      fedoseev::destroyWords(words, count);
      return 1;
    }
    fedoseev::uniTwo(words[i].cStr(), length1, str2, length2, result1);
    std::cout << "UNI-TWO: " << result1 << "\n";
    std::free(result1);

    char result2[alphabet_size + 1];
    fedoseev::shrSym(words[i].cStr(), result2);
    std::cout << "SHR-SYM: " << result2 << "\n";
  }

  fedoseev::destroyWords(words, count);
}
