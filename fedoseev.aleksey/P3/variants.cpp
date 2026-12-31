#include "variants.hpp"

void fedoseev::processMatrix(int* matrix, size_t rows, size_t cols)
{
  int k = 1;
  size_t top = 0;
  size_t bottom = rows;
  size_t left = 0;
  size_t right = cols;
  while (top < bottom && left < right)
  {
    for (size_t i = bottom; i > top; --i)
    {
      matrix[(i - 1) * cols + left] -= k;
      ++k;
    }
    ++left;
    for (size_t i = left; i < right; ++i)
    {
      matrix[top * cols + i] -= k;
      ++k;
    }
    ++top;
    if (left < right)
    {
      for (size_t i = top; i < bottom; ++i)
      {
        matrix[i * cols + right - 1] -= k;
        ++k;
      }
      --right;
    }
    if (top < bottom)
    {
      for (size_t i = right; i > left; --i)
      {
        matrix[(bottom - 1) * cols + i - 1] -= k;
        ++k;
      }
      --bottom;
    }
  }
}

bool fedoseev::checkLowerTriangular(const int* matrix, size_t rows, size_t cols)
{
  const size_t size = rows < cols ? rows : cols;
  if (size == 0)
  {
    return false;
  }
  for (size_t i = 0; i < size; ++i)
  {
    for (size_t j = i + 1; j < size; ++j)
    {
      if (matrix[i * cols + j] != 0)
      {
        return false;
      }
    }
  }
  return true;
}
