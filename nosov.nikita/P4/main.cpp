#include "ascii-string.hpp"
#include <cctype>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace nosov
{
  const char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
  const char vowels[] = "aeiou";

  bool isSeparator(char symbol)
  {
    return std::isspace(static_cast< unsigned char >(symbol)) != 0;
  }

  std::size_t countDifferentLetters(const char* const str)
  {
    std::size_t count = 0;
    for (std::size_t i = 0; alphabet[i] != '\0'; ++i)
    {
      const int lower = alphabet[i];
      const int upper = std::toupper(lower);
      if (std::strchr(str, lower) != nullptr || std::strchr(str, upper) != nullptr)
      {
        ++count;
      }
    }
    return count;
  }

  char* removeVowels(const char* const source, char* const result)
  {
    std::size_t result_size = 0;
    for (std::size_t i = 0; source[i] != '\0'; ++i)
    {
      const int lower = std::tolower(static_cast< unsigned char >(source[i]));
      if (std::strchr(vowels, lower) == nullptr)
      {
        result[result_size] = source[i];
        ++result_size;
      }
    }
    result[result_size] = '\0';
    return result;
  }
}

int main()
{
  const nosov::AsciiString* words = nullptr;
  try
  {
    std::size_t count = 0;
    words = nosov::readLine(std::cin, count, nosov::isSeparator);
    if (std::cin.bad() || (std::cin.fail() && count == 0))
    {
      delete[] words;
      std::cerr << "Input error\n";
      return 1;
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      const char* const word = words[i].cStr();
      nosov::AsciiString result(words[i]);
      std::cout << nosov::countDifferentLetters(word) << '\n';
      std::cout << nosov::removeVowels(word, result.data()) << '\n';
    }
  }
  catch (const std::bad_alloc&)
  {
    delete[] words;
    std::cerr << "Not enough memory\n";
    return 1;
  }
  delete[] words;
  return 0;
}
