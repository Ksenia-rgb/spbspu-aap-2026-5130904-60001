#include "string-tasks.hpp"
#include <cctype>
#include <cstddef>

char *grebenshchikov::latRmv(const char *const src, char *const result)
{
  size_t j = 0;
  for (size_t i = 0; src[i] != '\0'; ++i)
  {
    const unsigned char ch = src[i];
    if (!std::isalpha(ch))
    {
      result[j++] = src[i];
    }
  }
  result[j] = '\0';
  return result;
}

char *grebenshchikov::shrSym(const char *const str, char *const result)
{
  size_t j = 0;
  for (char letter = 'a'; letter <= 'z'; ++letter)
  {
    size_t i = 0;
    while (str[i] != '\0' && std::tolower(static_cast< unsigned char >(str[i])) != letter)
    {
      ++i;
    }
    if (str[i] == '\0')
    {
      result[j++] = letter;
    }
  }
  result[j] = '\0';
  return result;
}
