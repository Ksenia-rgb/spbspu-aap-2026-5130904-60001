#include "matrix.hpp"
#include <cstddef>

std::size_t nosov::findSeriesColumn(const Matrix& matrix)
{
  if (matrix.rows() == 0 || matrix.cols() == 0)
  {
    return 0;
  }
  std::size_t best_column = 1;
  std::size_t best_length = 1;
  for (std::size_t j = 0; j < matrix.cols(); ++j)
  {
    std::size_t length = 1;
    for (std::size_t i = 1; i < matrix.rows(); ++i)
    {
      if (matrix.get(i, j) == matrix.get(i - 1, j))
      {
        ++length;
      }
      else
      {
        length = 1;
      }
      if (length > best_length)
      {
        best_length = length;
        best_column = j + 1;
      }
    }
  }
  return best_column;
}

void nosov::fillIncreasingWave(Matrix& matrix)
{
  const std::size_t rows = matrix.rows();
  const std::size_t cols = matrix.cols();

  for (std::size_t i = 0; i < rows && cols != 0; ++i)
  {
    for (std::size_t j = 0; j < cols; ++j)
    {
      std::size_t level = i;
      if (j < level)
      {
        level = j;
      }
      if (rows - 1 - i < level)
      {
        level = rows - 1 - i;
      }
      if (cols - 1 - j < level)
      {
        level = cols - 1 - j;
      }
      const long long value = matrix.get(i, j);
      matrix.set(i, j, checkedInt(value + static_cast< long long >(level) + 1));
    }
  }
}
