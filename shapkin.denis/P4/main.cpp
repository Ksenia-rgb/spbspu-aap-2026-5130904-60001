#include <cstddef>
#include <iostream>
#include <new>

namespace shapkin {
  int contains(const char * str, char c) noexcept
  {
    for (size_t i = 0; str[i] != '\0'; ++i) {
      if (str[i] == c) {
        return 1;
      }
    }
    return 0;
  }

  char * excSnd(char * dest, const char * src, const char * exc) noexcept
  {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0'; ++i) {
      if (!contains(exc, src[i])) {
        dest[j] = src[i];
        ++j;
      }
    }
    dest[j] = '\0';
    return dest;
  }

  char * getLine(std::istream & in, size_t & len)
  {
    const size_t initialCapacity = 16;
    size_t capacity = initialCapacity;
    len = 0;
    char * str = new (std::nothrow) char[capacity];
    if (str == nullptr) {
      return nullptr;
    }

    char c = '\0';
    while (in.get(c) && c != '\n') {
      if (len + 1 == capacity) {
        capacity *= 2;
        char * const bigger = new (std::nothrow) char[capacity];
        if (bigger == nullptr) {
          delete[] str;
          return nullptr;
        }
        for (size_t i = 0; i < len; ++i) {
          bigger[i] = str[i];
        }
        delete[] str;
        str = bigger;
      }
      str[len] = c;
      ++len;
    }
    str[len] = '\0';
    return str;
  }
}

int main()
{
  size_t len = 0;
  char * const str = shapkin::getLine(std::cin, len);
  if (str == nullptr) {
    std::cerr << "Not enough memory\n";
    return 1;
  }

  if (std::cin.eof() && len == 0) {
    std::cerr << "Input error: no input\n";
    delete[] str;
    return 1;
  }

  char * const result = new (std::nothrow) char[len + 1];
  if (result == nullptr) {
    std::cerr << "Not enough memory\n";
    delete[] str;
    return 1;
  }

  std::cout << shapkin::excSnd(result, str, "abc") << '\n';

  delete[] result;
  delete[] str;
  return 0;
}
