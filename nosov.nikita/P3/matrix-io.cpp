#include "matrix-io.hpp"
#include "matrix.hpp"
#include <cstddef>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace nosov
{
  std::istream& readMatrix(std::istream& in, Matrix& matrix)
  {
    const std::size_t rows = matrix.rows();
    const std::size_t cols = matrix.cols();
    for (std::size_t i = 0; i < rows && cols != 0; ++i)
    {
      for (std::size_t j = 0; j < cols; ++j)
      {
        int value = 0;
        if (!(in >> value))
        {
          throw std::runtime_error("Can not read matrix");
        }
        matrix.set(i, j, value);
      }
    }
    return in;
  }

  std::ostream& writeMatrix(std::ostream& out, const Matrix& matrix)
  {
    out << matrix.rows() << ' ' << matrix.cols();
    for (std::size_t i = 0; i < matrix.rows() && matrix.cols() != 0; ++i)
    {
      for (std::size_t j = 0; j < matrix.cols(); ++j)
      {
        out << ' ' << matrix.get(i, j);
      }
    }
    return out << '\n';
  }
}
