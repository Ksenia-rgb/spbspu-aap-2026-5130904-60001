#include "ascii-string.hpp"
#include <cstddef>
#include <ios>
#include <istream>
#include <utility>

std::istream& nosov::readLine(std::istream& in, AsciiString& line)
{
  AsciiString result;
  char symbol = '\0';
  while (in.get(symbol) && symbol != '\n')
  {
    result.insert(result.size(), symbol);
  }
  if (in.eof() && result.size() != 0)
  {
    in.clear(in.rdstate() & ~std::ios::failbit);
  }
  line = std::move(result);
  return in;
}

char* nosov::readLine(std::istream& in)
{
  AsciiString line;
  readLine(in, line);
  char* const result = new char[line.size() + 1];
  for (std::size_t i = 0; i <= line.size(); ++i)
  {
    result[i] = line.cStr()[i];
  }
  return result;
}

nosov::AsciiString* nosov::readLine(std::istream& in, std::size_t& count, bool (*const separator)(char))
{
  AsciiString* words = nullptr;
  std::size_t capacity = 0;
  count = 0;
  bool new_word = true;
  char symbol = '\0';
  try
  {
    while (in.get(symbol) && symbol != '\n')
    {
      if (separator(symbol))
      {
        new_word = true;
        continue;
      }
      if (new_word)
      {
        if (count == capacity)
        {
          growWords(words, count, capacity);
        }
        ++count;
        new_word = false;
      }
      AsciiString& word = words[count - 1];
      word.insert(word.size(), symbol);
    }
  }
  catch (...)
  {
    delete[] words;
    throw;
  }
  return words;
}
