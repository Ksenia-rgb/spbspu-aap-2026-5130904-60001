#include "variants.hpp"

#include <cstddef>

namespace sharov {
  long long getMinAntiDiagonalSum(const long long *data, std::size_t rows, std::size_t columns)
  {
    const std::size_t size = rows < columns ? rows : columns;
    if (size == 0) {
      return 0;
    }
    long long minimum = 0;
    bool has_value = false;
    const std::size_t diagonal_count = 2 * size - 1;
    for (std::size_t diagonal_index = 0; diagonal_index < diagonal_count; ++diagonal_index) {
      const std::size_t first_row = diagonal_index < size ? 0 : diagonal_index - size + 1;
      const std::size_t last_row = diagonal_index < size ? diagonal_index : size - 1;
      long long sum = 0;
      for (std::size_t row = first_row; row <= last_row; ++row) {
        sum += data[row * columns + (diagonal_index - row)];
      }
      if (!has_value || sum < minimum) {
        minimum = sum;
        has_value = true;
      }
    }
    return minimum;
  }

  void addWaveLayerIncrements(long long *data, std::size_t rows, std::size_t columns)
  {
    for (std::size_t row = 0; row < rows; ++row) {
      const std::size_t opposite_row = rows - 1 - row;
      for (std::size_t column = 0; column < columns; ++column) {
        const std::size_t opposite_column = columns - 1 - column;
        std::size_t layer = row < column ? row : column;
        if (opposite_row < layer) {
          layer = opposite_row;
        }
        if (opposite_column < layer) {
          layer = opposite_column;
        }
        data[row * columns + column] += static_cast< long long >(layer) + 1;
      }
    }
  }
}
