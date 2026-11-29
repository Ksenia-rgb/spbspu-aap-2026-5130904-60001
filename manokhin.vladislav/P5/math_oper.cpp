#include "math_oper.hpp"
#include <cstddef>
#include <stdexcept>

namespace manokhin {
  double abs(double a)
  {
    return a < 0 ? -a : a;
  }

  double min(double a, double b)
  {
    return a < b ? a : b;
  }

  double max(double a, double b)
  {
    return a > b ? a : b;
  }

  double pow(const double a, const int power)
  {
    if (power == 0) {
      return 1;
    }
    double res = a;
    for (int i = 1; i < power; ++i) {
      res *= a;
    }
    return res;
  }

  double fact(const size_t n)
  {
    if (n == 1) {
      return 1;
    }
    return n * fact(n - 1);
  }

  double sqrt(const double a)
  {
    if (a < 0) {
      throw std::invalid_argument("Square root of negative number");
    }
    double x = 1;
    for (int i = 0; i < 20; ++i) {
      x = 0.5 * (x + a / x);
    }
    return x;
  }

  double pythagoras(double a, double b)
  {
    return sqrt(a * a + b * b);
  }

  double sinus(const double angle)
  {
    const double radians = angle * PI / 180.0;
    double res = 0;

    size_t j = 1;
    for (size_t i = 0; i < 16; ++i) {
      res += pow(-1, i) * pow(radians, j) / fact(j);
      j += 2;
    }

    return res;
  }

  double cosinus(const double angle)
  {
    const int a = angle > 90 && angle < 270 ? -1 : 1;
    return a * sqrt(1 - pow(sinus(angle), 2));
  }

  double tan(const double angle)
  {
    if (angle == 90 || angle == 270) {
      throw std::invalid_argument("Tan is not defined");
    }
    return sinus(angle) / cosinus(angle);
  }
}
