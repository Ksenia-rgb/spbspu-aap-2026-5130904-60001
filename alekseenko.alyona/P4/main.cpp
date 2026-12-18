#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>

namespace alekseenko {
  char * rmvVow(const char * src, char * dst) {
    char * out = dst;
    for (; *src; ++src) {
      int c = std::tolower(static_cast<unsigned char>(*src));
      if (!std::strchr("aeiou", c) || c == 0) {
        *out++ = *src;
      }
    }
    *out = '\0';
    return dst;
  }

  char * dgtSnd(const char * first, const char * second, char * dst) {
    char * out = dst;
    for (; *first; ++first) {
      *out++ = *first;
    }
    for (; *second; ++second) {
      if (std::isdigit(static_cast<unsigned char>(*second))) {
        *out++ = *second;
      }
    }
    *out = '\0';
    return dst;
  }
}

char * readLine(std::istream & in) {
  size_t cap = 16, len = 0;
  char * buf = static_cast<char *>(std::malloc(cap));
  if (!buf) {
    return nullptr;
  }
  char c = 0;
  while (in.get(c) && c != '\n') {
    if (len + 1 >= cap) {
      char * tmp = static_cast<char *>(std::realloc(buf, cap * 2));
      if (!tmp) {
        std::free(buf);
        return nullptr;
      }
      buf = tmp;
      cap *= 2;
    }
    buf[len++] = c;
  }
  buf[len] = '\0';
  return buf;
}

int main() {
  const char * second = "g1h2k";
  char * line = readLine(std::cin);
  if (!line) {
    std::cerr << "Cannot allocate memory\n";
    return 1;
  }
  size_t n = std::strlen(line);
  char * r1 = static_cast<char *>(std::malloc(n + 1));
  char * r2 = static_cast<char *>(std::malloc(n + std::strlen(second) + 1));
  if (!r1 || !r2) {
    std::cerr << "Cannot allocate memory\n";
    std::free(line);
    std::free(r1);
    std::free(r2);
    return 1;
  }
  std::cout << alekseenko::rmvVow(line, r1) << "\n";
  std::cout << alekseenko::dgtSnd(line, second, r2) << "\n";
  std::free(line);
  std::free(r1);
  std::free(r2);
  return 0;
}
