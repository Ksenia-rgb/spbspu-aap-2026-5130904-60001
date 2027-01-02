#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP

#include <iosfwd>
#include "matrix.hpp"

namespace nosov
{
  std::istream& readMatrix(std::istream& in, Matrix& matrix);
  std::ostream& writeMatrix(std::ostream& out, const Matrix& matrix);
}

#endif
