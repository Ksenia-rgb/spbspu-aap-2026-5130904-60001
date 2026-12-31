#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include <cstddef>

namespace fedoseev
{
  void processMatrix(int* matrix, size_t rows, size_t cols);
  bool checkLowerTriangular(const int* matrix, size_t rows, size_t cols);
}

#endif
