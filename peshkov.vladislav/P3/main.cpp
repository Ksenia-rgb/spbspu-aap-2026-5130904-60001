#include <iostream>
#include <fstream>
#include <cstdlib>
#include <memory>
#include <new>
#include "matrix.hpp"

int main(int argc, char** argv)
{
  constexpr size_t max_fixed_size = 10000;

  if (argc != 4)
  {
    std::cerr << "Invalid arguments count\n";
    return 1;
  }

  char* end = nullptr;
  const long num = std::strtol(argv[1], std::addressof(end), 10);
  if (*argv[1] == '\0' || *end != '\0' || (num != 1 && num != 2))
  {
    std::cerr << "Invalid first parameter\n";
    return 1;
  }

  std::ifstream input(argv[2]);
  if (!input.is_open())
  {
    std::cerr << "Cannot open input file\n";
    return 2;
  }

  long long r_in = 0;
  long long c_in = 0;
  if (!(input >> r_in >> c_in) || r_in < 0 || c_in < 0)
  {
    std::cerr << "Invalid matrix dimensions\n";
    return 2;
  }

  const size_t rows = static_cast< size_t >(r_in);
  const size_t cols = static_cast< size_t >(c_in);

  if (num == 1 && rows * cols > max_fixed_size)
  {
    std::cerr << "Matrix size exceeds fixed limit\n";
    return 2;
  }

  int fixed_buf[max_fixed_size];
  int* dyn_buf = nullptr;
  int* matrix = fixed_buf;

  if (num == 2)
  {
    try
    {
      dyn_buf = new int[rows * cols];
      matrix = dyn_buf;
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Memory allocation failed\n";
      return 2;
    }
  }

  if (!peshkov::readMatrix(input, matrix, rows, cols))
  {
    delete[] dyn_buf;
    std::cerr << "Invalid matrix elements\n";
    return 2;
  }

  std::ofstream output(argv[3]);
  if (!output.is_open())
  {
    delete[] dyn_buf;
    std::cerr << "Cannot open output file\n";
    return 2;
  }

  output << peshkov::countNzrDig(matrix, rows, cols) << "\n";
  peshkov::lftBotCnt(matrix, rows, cols);
  peshkov::printMatrix(output, matrix, rows, cols) << "\n";

  delete[] dyn_buf;
  return 0;
}
