#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cctype>

namespace fedoseev
{
  char* expand(const char* str, size_t new_size)
  {
    char* const result = static_cast< char* >(malloc(sizeof(char) * new_size));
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

  char* readLine(size_t* length)
  {
    const size_t default_capacity = 16;
    size_t capacity = default_capacity;
    char* result = static_cast< char* >(malloc(sizeof(char) * capacity));
    if (!result)
    {
      std::cerr << "Memory allocation error\n";
      return nullptr;
    }

    char symbol = 0;
    size_t i = 0;
    while (std::cin.get(symbol) && symbol != '\n')
    {
      result[i] = symbol;
      ++i;
      if (i + 1 >= capacity)
      {
        capacity *= 2;
        result[i] = '\0';
        char* const temp = result;
        result = expand(temp, capacity);
        if (!result)
        {
          free(temp);
          return nullptr;
        }
        free(temp);
      }
    }
    if (!std::cin && i == 0)
    {
      std::cerr << "No input\n";
      free(result);
      return nullptr;
    }
    result[i] = '\0';
    *length = i;
    return result;
  }

  void uniTwo(const char* str1, size_t len1, const char* str2, size_t len2, char* result)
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

  void shrSym(const char* str, char* result)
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
}

int main()
{
  const size_t alphabet_size = 26;
  size_t length1 = 0;
  char* const str1 = fedoseev::readLine(&length1);
  if (!str1)
  {
    return 1;
  }
  const char* const str2 = "def_";
  const size_t length2 = std::strlen(str2);

  char* const result1 = static_cast< char* >(malloc((length1 + length2 + 1) * sizeof(char)));
  if (!result1)
  {
    std::cerr << "Memory allocation error\n";
    free(str1);
    return 1;
  }
  fedoseev::uniTwo(str1, length1, str2, length2, result1);
  std::cout << "UNI-TWO: " << result1 << "\n";
  free(result1);

  char result2[alphabet_size + 1];
  fedoseev::shrSym(str1, result2);
  std::cout << "SHR-SYM: " << result2 << "\n";

  free(str1);
  return 0;
}
