#include "read-line.hpp"
#include <istream>
#include <utility>
#include "expand.hpp"

std::istream& fedoseev::readLine(std::istream& input, AsciiString& str)
{
  str = AsciiString();
  bool extracted = false;
  char symbol = 0;
  while (input.get(symbol))
  {
    extracted = true;
    if (symbol == '\n')
    {
      break;
    }
    str.insert(str.size(), symbol);
  }
  if (extracted && input.eof())
  {
    input.clear(std::ios::eofbit);
  }
  return input;
}

std::istream& fedoseev::readLine(std::istream& input, AsciiString*& words, size_t& count,
    bool (*isDelimiter)(char))
{
  AsciiString word;
  bool extracted = false;
  char symbol = 0;
  while (input.get(symbol))
  {
    extracted = true;
    if (symbol == '\n')
    {
      break;
    }
    if (!isDelimiter(symbol))
    {
      word.insert(word.size(), symbol);
    }
    else if (!word.empty())
    {
      appendWord(words, count, std::move(word));
    }
  }
  if (!word.empty())
  {
    appendWord(words, count, std::move(word));
  }
  if (extracted && input.eof())
  {
    input.clear(std::ios::eofbit);
  }
  return input;
}
