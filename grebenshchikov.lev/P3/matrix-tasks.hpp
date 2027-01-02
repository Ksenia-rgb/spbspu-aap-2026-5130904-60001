#ifndef MATRIX_TASKS_HPP
#define MATRIX_TASKS_HPP

#include <cstddef>

namespace grebenshchikov
{
  size_t cntColNsm(const int *mtx, size_t rows, size_t cols);
  bool uppTriMtx(const int *mtx, size_t rows, size_t cols);
}

#endif
