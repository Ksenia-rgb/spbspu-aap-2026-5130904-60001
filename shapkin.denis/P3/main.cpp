#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

namespace shapkin {
  size_t countLocalMax(const long long * a, size_t rows, size_t cols) noexcept
  {
    size_t count = 0;
    for (size_t i = 1; i + 1 < rows; ++i) {
      for (size_t j = 1; j + 1 < cols; ++j) {
        const long long value = a[i * cols + j];
        bool is_max = true;
        for (size_t row = i - 1; row <= i + 1 && is_max; ++row) {
          for (size_t col = j - 1; col <= j + 1 && is_max; ++col) {
            if ((row != i || col != j) && a[row * cols + col] >= value) {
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

  void spiral(long long * a, size_t rows, size_t cols) noexcept
  {
    if (rows == 0 || cols == 0) {
      return;
    }

    size_t top = 0;
    size_t bottom = rows;
    size_t left = 0;
    size_t right = cols;
    long long step = 1;

    while (top < bottom && left < right) {
      for (size_t i = bottom; i > top; --i) {
        a[(i - 1) * cols + left] -= step++;
      }
      ++left;

      for (size_t j = left; j < right; ++j) {
        a[top * cols + j] -= step++;
      }
      ++top;

      if (left < right) {
        for (size_t i = top; i < bottom; ++i) {
          a[i * cols + right - 1] -= step++;
        }
        --right;
      }

      if (top < bottom) {
        for (size_t j = right; j > left; --j) {
          a[(bottom - 1) * cols + j - 1] -= step++;
        }
        --bottom;
      }
    }
  }

  std::istream & readArray(std::istream & in, long long * a, size_t size)
  {
    for (size_t i = 0; i < size && in; ++i) {
      in >> a[i];
    }
    return in;
  }

  std::ostream & writeMatrix(std::ostream & out, const long long * a, size_t rows, size_t cols)
  {
    out << rows << ' ' << cols;
    for (size_t i = 0; i < rows * cols; ++i) {
      out << ' ' << a[i];
    }
    return out;
  }
}

int main(int argc, char * argv[])
{
  if (argc != 4) {
    std::cerr << "Wrong number of arguments\n";
    return 1;
  }

  char * end = nullptr;
  const int base = 10;
  const long long num = std::strtoll(argv[1], &end, base);
  if (end == argv[1] || *end != '\0') {
    std::cerr << "First parameter is not a number\n";
    return 1;
  }
  if (num != 1 && num != 2) {
    std::cerr << "First parameter is out of range\n";
    return 1;
  }

  std::ifstream in(argv[2]);
  if (!in) {
    std::cerr << "Cannot open input file\n";
    return 2;
  }

  long long input_rows = 0;
  long long input_cols = 0;
  if (!(in >> input_rows >> input_cols) || input_rows < 0 || input_cols < 0) {
    std::cerr << "Input is not a two-dimensional array\n";
    return 2;
  }

  const size_t rows = static_cast< size_t >(input_rows);
  const size_t cols = static_cast< size_t >(input_cols);
  const size_t max_dynamic_size = std::numeric_limits< size_t >::max() / sizeof(long long);
  if (cols != 0 && rows > max_dynamic_size / cols) {
    std::cerr << "Matrix is too big\n";
    return 2;
  }
  const size_t size = rows * cols;

  const size_t max_fixed_size = 10000;
  long long fixed_array[max_fixed_size] = {};
  long long * dynamic_array = nullptr;
  long long * a = fixed_array;

  if (num == 1 && size > max_fixed_size) {
    std::cerr << "Matrix is too big\n";
    return 2;
  }
  if (num == 2 && size > 0) {
    dynamic_array = static_cast< long long * >(std::malloc(size * sizeof(long long)));
    if (dynamic_array == nullptr) {
      std::cerr << "Not enough memory\n";
      return 2;
    }
    a = dynamic_array;
  }

  char extra = '\0';
  if (!shapkin::readArray(in, a, size) || in >> extra) {
    std::cerr << "Input is not a two-dimensional array\n";
    std::free(dynamic_array);
    return 2;
  }

  std::ofstream out(argv[3]);
  if (!out) {
    std::cerr << "Cannot open output file\n";
    std::free(dynamic_array);
    return 2;
  }

  out << shapkin::countLocalMax(a, rows, cols) << '\n';
  shapkin::spiral(a, rows, cols);
  shapkin::writeMatrix(out, a, rows, cols) << '\n';

  std::free(dynamic_array);
  return 0;
}
