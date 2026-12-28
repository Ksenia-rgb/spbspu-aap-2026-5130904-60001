#include "string-io.hpp"
#include <cctype>
#include <cstddef>
#include <cstring>
#include <ios>
#include <istream>
#include <utility>
#include "array-growth.hpp"
#include "string.hpp"

std::istream &grebenshchikov::readStr(std::istream &in, String &str)
{
  String result;
  char ch = 0;
  while (in.get(ch) && ch != '\n')
  {
    result.insert(result.size(), ch);
  }
  if (in.eof() && !in.bad() && result.size() != 0)
  {
    in.clear(in.rdstate() & ~std::ios_base::failbit);
  }
  str = std::move(result);
  return in;
}

char *grebenshchikov::readStr(std::istream &in, size_t &size)
{
  String str;
  readStr(in, str);
  size = str.size();
  char *const result = new char[size + 1];
  std::memcpy(result, str.cStr(), size + 1);
  return result;
}

bool grebenshchikov::isSpace(char ch)
{
  return std::isspace(static_cast< unsigned char >(ch)) != 0;
}

size_t grebenshchikov::readStr(std::istream &in, String *&words, bool (*const is_separator)(char))
{
  size_t count = 0;
  size_t capacity = 0;
  bool new_word = true;
  char ch = 0;
  while (in.get(ch) && ch != '\n')
  {
    if (is_separator(ch))
    {
      new_word = true;
      continue;
    }
    if (new_word)
    {
      if (count == capacity)
      {
        extendWords(words, capacity);
      }
      ++count;
      new_word = false;
    }
    String &word = words[count - 1];
    word.insert(word.size(), ch);
  }
  return count;
}
