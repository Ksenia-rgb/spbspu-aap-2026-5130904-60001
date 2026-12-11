#include "matrix-io.hpp"

#include <cstddef>

namespace sharov {
  std::istream &readMatrixSize(std::istream &input, std::size_t &rows, std::size_t &columns)
  {
    input >> rows >> columns;
    return input;
  }

  std::istream &readMatrix(std::istream &input, long long *data, std::size_t element_count)
  {
    for (std::size_t index = 0; index < element_count; ++index) {
      input >> data[index];
    }
    return input;
  }

  std::ostream &writeMatrix(std::ostream &output, const long long *data, std::size_t rows, std::size_t columns)
  {
    output << rows << ' ' << columns;
    const std::size_t element_count = rows * columns;
    for (std::size_t index = 0; index < element_count; ++index) {
      output << ' ' << data[index];
    }
    output << '\n';
    return output;
  }
}
