#include "variants.hpp"
#include <cctype>

void fedoseev::uniTwo(const char* str1, size_t len1, const char* str2, size_t len2, char* result)
{
  size_t index = 0;
  size_t i = 0;
  while (i < len1 || i < len2)
  {
    if (i < len1)
    {
      result[index] = str1[i];
      ++index;
    }
    if (i < len2)
    {
      result[index] = str2[i];
      ++index;
    }
    ++i;
  }
  result[index] = '\0';
}

void fedoseev::shrSym(const char* str, char* result)
{
  size_t index = 0;
  for (char letter = 'a'; letter <= 'z'; ++letter)
  {
    bool found = false;
    for (size_t j = 0; str[j] != '\0'; ++j)
    {
      if (std::tolower(static_cast< unsigned char >(str[j])) == letter)
      {
        found = true;
        break;
      }
    }
    if (!found)
    {
      result[index] = letter;
      ++index;
    }
  }
  result[index] = '\0';
}
