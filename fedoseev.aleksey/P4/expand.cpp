#include "expand.hpp"
#include <iostream>
#include <cstdlib>
#include <new>
#include <utility>

char* fedoseev::expand(const char* str, size_t new_size)
{
  char* const result = static_cast< char* >(std::malloc(sizeof(char) * new_size));
  if (!result)
  {
    std::cerr << "Memory allocation error\n";
    return nullptr;
  }

  size_t i = 0;
  for (; str[i] != '\0'; ++i)
  {
    result[i] = str[i];
  }
  result[i] = '\0';

  return result;
}

void fedoseev::destroyWords(AsciiString* words, size_t count) noexcept
{
  for (size_t i = 0; i < count; ++i)
  {
    words[i].~AsciiString();
  }
  std::free(words);
}

void fedoseev::appendWord(AsciiString*& words, size_t& count, AsciiString&& word)
{
  void* const memory = std::malloc(sizeof(AsciiString) * (count + 1));
  if (!memory)
  {
    throw std::bad_alloc();
  }
  AsciiString* const result = static_cast< AsciiString* >(memory);
  for (size_t i = 0; i < count; ++i)
  {
    new (result + i) AsciiString(std::move(words[i]));
  }
  new (result + count) AsciiString(std::move(word));
  destroyWords(words, count);
  words = result;
  ++count;
}
