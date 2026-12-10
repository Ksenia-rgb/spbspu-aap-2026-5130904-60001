#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <new>

namespace benzer {

  std::size_t countLocalMax(const int* matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t count = 0;

    for (std::size_t i = 1; i + 1 < rows; ++i) {
      for (std::size_t j = 1; j + 1 < cols; ++j) {
        const int value = matrix[i * cols + j];
        bool is_max = true;

        for (std::size_t di = 0; di < 3; ++di) {
          for (std::size_t dj = 0; dj < 3; ++dj) {
            if (di == 1 && dj == 1) {
              continue;
            }

            const std::size_t neighbor_row = i + di - 1;
            const std::size_t neighbor_col = j + dj - 1;

            const int neighbor = matrix[neighbor_row * cols + neighbor_col];

            if (value <= neighbor) {
              is_max = false;
            }
          }
        }

        if (is_max) {
          ++count;
        }
      }
    }

    return count;
  }

  std::size_t countLocalMin(const int* matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t count = 0;

    for (std::size_t i = 1; i + 1 < rows; ++i) {
      for (std::size_t j = 1; j + 1 < cols; ++j) {
        const int value = matrix[i * cols + j];
        bool is_min = true;

        for (std::size_t di = 0; di < 3; ++di) {
          for (std::size_t dj = 0; dj < 3; ++dj) {
            if (di == 1 && dj == 1) {
              continue;
            }

            const std::size_t neighbor_row = i + di - 1;
            const std::size_t neighbor_col = j + dj - 1;

            const int neighbor = matrix[neighbor_row * cols + neighbor_col];

            if (value >= neighbor) {
              is_min = false;
            }
          }
        }

        if (is_min) {
          ++count;
        }
      }
    }

    return count;
  }

}

int main(int argc, char* argv[])
{
  if (argc != 4) {
    std::cerr << "Error: expected 3 arguments\n";
    return 1;
  }

  if ((argv[1][0] != '1' && argv[1][0] != '2') || argv[1][1] != '\0') {
    std::cerr << "Error: invalid mode\n";
    return 1;
  }

  const int mode = argv[1][0] - '0';

  std::ifstream input(argv[2]);

  if (!input) {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  long long input_rows = 0;
  long long input_cols = 0;

  if (!(input >> input_rows >> input_cols) || input_rows < 0 || input_cols < 0
      || ((input_rows == 0) != (input_cols == 0))) {
    std::cerr << "Error: invalid matrix dimensions\n";
    return 2;
  }

  const std::size_t rows = static_cast< std::size_t >(input_rows);
  const std::size_t cols = static_cast< std::size_t >(input_cols);

  if (rows != 0 && cols > std::numeric_limits< std::size_t >::max() / rows) {
    std::cerr << "Error: matrix is too large\n";
    return 2;
  }

  const std::size_t size = rows * cols;

  constexpr std::size_t fixed_capacity = 10000;

  if (mode == 1 && size > fixed_capacity) {
    std::cerr << "Error: matrix exceeds fixed array limit\n";
    return 2;
  }

  int fixed_matrix[fixed_capacity] = {};
  int* dynamic_matrix = nullptr;
  int* matrix = std::addressof(fixed_matrix[0]);

  if (mode == 2) {
    try {
      dynamic_matrix = new int[size];
    } catch (const std::bad_alloc&) {
      std::cerr << "Error: memory allocation failed\n";
      return 2;
    }

    matrix = dynamic_matrix;
  }

  for (std::size_t i = 0; i < size; ++i) {
    long long value = 0;

    if (!(input >> value) || value < std::numeric_limits< int >::min() || value > std::numeric_limits< int >::max()) {
      std::cerr << "Error: invalid matrix data\n";
      delete[] dynamic_matrix;
      return 2;
    }

    matrix[i] = static_cast< int >(value);
  }

  std::ofstream output(argv[3]);

  if (!output) {
    std::cerr << "Error: cannot open output file\n";
    delete[] dynamic_matrix;
    return 2;
  }

  const std::size_t max_count = benzer::countLocalMax(matrix, rows, cols);

  const std::size_t min_count = benzer::countLocalMin(matrix, rows, cols);

  output << max_count << '\n';
  output << min_count << '\n';

  delete[] dynamic_matrix;

  return 0;
}
