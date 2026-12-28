#include <cstddef>
#include <iostream>
#include <new>
#include "string.hpp"
#include "string-io.hpp"
#include "string-tasks.hpp"

int main()
{
  grebenshchikov::String *words = nullptr;
  try
  {
    const size_t count = grebenshchikov::readStr(std::cin, words, grebenshchikov::isSpace);
    if (count == 0)
    {
      std::cerr << "Empty input\n";
      return 1;
    }

    char shr_res[grebenshchikov::alphabet_size + 1] = {};
    for (size_t i = 0; i < count; ++i)
    {
      const grebenshchikov::String &word = words[i];
      char *const lat_res = new char[word.size() + 1];
      std::cout << grebenshchikov::latRmv(word.cStr(), lat_res) << '\n';
      std::cout << grebenshchikov::shrSym(word.cStr(), shr_res) << '\n';
      delete[] lat_res;
    }
  }
  catch (const std::bad_alloc &)
  {
    delete[] words;
    std::cerr << "Not enough memory\n";
    return 1;
  }
  delete[] words;
  return 0;
}
