#include "matrix-tasks.hpp"
#include <cstddef>

size_t grebenshchikov::cntColNsm(const int *const mtx, size_t rows, size_t cols)
{
  size_t count = 0;
  for (size_t i = 0; i < cols; ++i)
  {
    int flag = 0;
    for (size_t j = 1; j < rows; ++j)
    {
      const int preel = mtx[(j - 1) * cols + i];
      if (mtx[j * cols + i] == preel)
      {
        flag = 1;
        break;
      }
    }
    if (flag == 0)
    {
      ++count;
    }
  }
  return count;
}

bool grebenshchikov::uppTriMtx(const int *const mtx, size_t rows, size_t cols)
{
  if (rows == 0 || cols == 0)
  {
    return false;
  }
  for (size_t i = 0; i < rows; ++i)
  {
    for (size_t j = 0; j < cols; ++j)
    {
      if (i > j && mtx[i * cols + j] != 0)
      {
        return false;
      }
    }
  }
  return true;
}
