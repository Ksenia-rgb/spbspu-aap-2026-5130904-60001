#ifndef TAYLOR_HPP
#define TAYLOR_HPP

#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace alekseenko {

  inline double taylorArsinh(double x, std::size_t k, double error)
  {
    if (error <= 0.0) {
      throw std::invalid_argument("Error must be positive");
    }
    if (k == 0) {
      throw std::runtime_error("Precision not achieved");
    }
    double sum = x;
    double term = x;
    if (std::abs(term) < error) {
      return sum;
    }
    for (std::size_t n = 1; n < k; ++n) {
      const double two_n = 2.0 * n;
      const double num = (two_n - 1.0) * (two_n - 1.0);
      const double den = two_n * (two_n + 1.0);
      term *= -x * x * num / den;
      sum += term;
      if (std::abs(term) < error) {
        return sum;
      }
    }
    throw std::runtime_error("Precision not achieved");
  }

  inline double standardArsinh(double x)
  {
    return std::log(x + std::sqrt(1.0 + x * x));
  }

  inline bool isInDomain(double /*x*/)
  {
    return true;
  }
}

#endif
