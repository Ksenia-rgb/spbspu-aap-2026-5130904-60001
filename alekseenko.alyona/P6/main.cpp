#include <cmath>
#include <cstddef>
#include <iostream>

#include <taylor.hpp>

namespace alekseenko {

  const double step = 0.05;
  const double error = 1e-6;
  const double eps_guard = 1e-9;

  namespace {

    void printRow(double x, std::size_t k)
    {
      std::cout << x << " ";
      try {
        std::cout << taylorArsinh(x, k, error);
      } catch (const std::exception &) {
        std::cout << "<MATH ERROR>";
      }
      std::cout << " " << standardArsinh(x) << "\n";
    }
  }

  int run()
  {
    double start = 0.0;
    double end = 0.0;
    std::size_t k = 0;

    if (!(std::cin >> start >> end >> k)) {
      std::cerr << "Error: expected interval boundaries and number of terms\n";
      return 1;
    }

    if (start >= end) {
      std::cerr << "Error: invalid interval\n";
      return 1;
    }

    if (!isInDomain(start) || !isInDomain(end)) {
      std::cerr << "Error: interval is not within the domain\n";
      return 1;
    }

    printRow(start, k);
    for (std::size_t i = 1; ; ++i) {
      const double x = start + i * step;
      if (x >= end - step * eps_guard) {
        break;
      }
      printRow(x, k);
    }
    printRow(end, k);

    return 0;
  }
}

int main()
{
  return alekseenko::run();
}
