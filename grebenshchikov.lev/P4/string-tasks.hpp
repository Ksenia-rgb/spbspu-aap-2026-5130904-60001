#ifndef STRING_TASKS_HPP
#define STRING_TASKS_HPP

#include <cstddef>

namespace grebenshchikov
{
  constexpr size_t alphabet_size = 26;

  char *latRmv(const char *src, char *result);
  char *shrSym(const char *str, char *result);
}

#endif
