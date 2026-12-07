#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <new>

namespace alekseenko {
  const int arg_error = 1;
  const int data_error = 2;
  const int expected_arg_count = 4;
  const long fixed_mode = 1;
  const long dynamic_mode = 2;
  const std::size_t max_fixed_size = 10000;

  long parseMode(const char * text)
  {
    char * end = nullptr;
    const long value = std::strtol(text, & end, 10);
    if ((end == text) || (*end != '\0')) {
      return 0;
    }
    if ((value == fixed_mode) || (value == dynamic_mode)) {
      return value;
    }
    return 0;
  }

  std::istream & readMatrix(std::istream & input, int * matrix, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      input >> matrix[i];
    }
    return input;
  }

  std::size_t findLongestSeriesColumn(const int * matrix, std::size_t rows, std::size_t cols)
  {
    if ((rows == 0) || (cols == 0)) {
      return 0;
    }
    std::size_t best_len = 1;
    std::size_t best_col = 1;
    for (std::size_t col = 0; col < cols; ++col) {
      std::size_t len = 1;
      for (std::size_t row = 1; row < rows; ++row) {
        if (matrix[row * cols + col] == matrix[(row - 1) * cols + col]) {
          ++len;
        } else {
          len = 1;
        }
        if (len > best_len) {
          best_len = len;
          best_col = col + 1;
        }
      }
    }
    return best_col;
  }

  long long findMinDiagonalSum(const int * matrix, std::size_t rows, std::size_t cols)
  {
    if ((rows == 0) || (cols == 0)) {
      return 0;
    }
    const std::size_t diagonal_count = rows + cols - 1;
    long long min_sum = 0;
    for (std::size_t d = 0; d < diagonal_count; ++d) {
      const std::size_t first_row = (d >= cols) ? (d - cols + 1) : 0;
      const std::size_t last_row = (d < rows) ? d : (rows - 1);
      long long sum = 0;
      for (std::size_t row = first_row; row <= last_row; ++row) {
        sum += matrix[row * cols + (d - row)];
      }
      if ((d == 0) || (sum < min_sum)) {
        min_sum = sum;
      }
    }
    return min_sum;
  }
}

int main(int argc, char ** argv)
{
  if (argc != alekseenko::expected_arg_count) {
    std::cerr << "Error: expected arguments: num input output\n";
    return alekseenko::arg_error;
  }
  const long mode = alekseenko::parseMode(argv[1]);
  if (mode == 0) {
    std::cerr << "Error: num must be 1 or 2\n";
    return alekseenko::arg_error;
  }

  std::ifstream input(argv[2]);
  if (!input) {
    std::cerr << "Error: cannot open input file\n";
    return alekseenko::data_error;
  }
  std::size_t rows = 0;
  std::size_t cols = 0;
  input >> rows >> cols;
  if (!input) {
    std::cerr << "Error: invalid matrix size\n";
    return alekseenko::data_error;
  }
  if ((cols != 0) && (rows > std::numeric_limits< std::size_t >::max() / cols)) {
    std::cerr << "Error: matrix is too large\n";
    return alekseenko::data_error;
  }
  const std::size_t count = rows * cols;

  int fixed_array[alekseenko::max_fixed_size] = {};
  std::unique_ptr< int[] > dynamic_array;
  int * matrix = fixed_array;
  if (mode == alekseenko::dynamic_mode) {
    try {
      dynamic_array = std::make_unique< int[] >(count);
    } catch (const std::bad_alloc &) {
      std::cerr << "Error: memory allocation failed\n";
      return alekseenko::data_error;
    }
    matrix = dynamic_array.get();
  } else if (count > alekseenko::max_fixed_size) {
    std::cerr << "Error: matrix is too large for fixed array\n";
    return alekseenko::data_error;
  }

  if (!alekseenko::readMatrix(input, matrix, count)) {
    std::cerr << "Error: invalid matrix data\n";
    return alekseenko::data_error;
  }

  std::ofstream output(argv[3]);
  if (!output) {
    std::cerr << "Error: cannot open output file\n";
    return alekseenko::data_error;
  }
  output << alekseenko::findLongestSeriesColumn(matrix, rows, cols) << ' '
    << alekseenko::findMinDiagonalSum(matrix, rows, cols) << '\n';
  return 0;
}
