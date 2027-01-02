#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include <cstddef>

namespace degtyarev
{
  char *uniTwo(const char *str, const char *str2, size_t size, size_t size2, char *sumstr) noexcept;
  char *shrSym(const char *str, size_t size, char *res) noexcept;
}

#endif
