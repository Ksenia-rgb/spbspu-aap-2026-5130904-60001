#include "shape.hpp"
#include <cmath>
#include <stdexcept>

namespace zahovaev {
  double Shape::umn(double a, double b)
  {
    return a * b;
  }

  double Shape::slozh(double a, double b)
  {
    return a + b;
  }

  void Shape::isNotOverflow(double a, double b, double (*func)(double a, double b))
  {
    if (!std::isfinite(func(a, b))) {
      std::logic_error("Shape: Overflow");
    }
  }

  void Shape::isMoveCan(double x1, double x2, double y1, double y2)
  {
    try {
      isNotOverflow(x1, x2, slozh);
      isNotOverflow(y1, y2, slozh);
    } catch (...) {
      throw std::logic_error("Shape::isMoveCan: Overflow");
    }
  }
}
