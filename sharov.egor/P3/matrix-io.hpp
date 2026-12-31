#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <cstddef>
#include <istream>
#include <ostream>

namespace sharov {
  std::istream &readMatrixSize(std::istream &input, std::size_t &rows, std::size_t &columns);
  std::istream &readMatrix(std::istream &input, long long *data, std::size_t element_count);
  std::ostream &writeMatrix(std::ostream &output, const long long *data, std::size_t rows, std::size_t columns);
}

#endif
