#include <iostream>
#include <fstream>
#include <cstdlib>
#include "variants.hpp"

int main(int argc, char* argv[])
{
  using namespace fedoseev;
  const size_t maxSize = 10000;
  if (argc < 4)
  {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  if (argc > 4)
  {
    std::cerr << "Too many arguments\n";
    return 1;
  }

  char* end = nullptr;
  const long num = std::strtol(argv[1], &end, 10);
  if (end == argv[1] || *end != '\0')
  {
    std::cerr << "First parameter is not a number\n";
    return 1;
  }
  if (num < 1 || num > 2)
  {
    std::cerr << "First parameter is out of range\n";
    return 1;
  }
  std::ifstream fin(argv[2]);
  if (!fin.is_open())
  {
    std::cerr << "Cannot open input file\n";
    return 2;
  }

  size_t rows = 0;
  size_t cols = 0;

  if (!(fin >> rows >> cols))
  {
    std::cerr << "Cannot read file\n";
    return 2;
  }

  int* matrix = nullptr;
  int* dynamic = nullptr;
  int fixed_matrix[maxSize] = {};
  if (num == 1)
  {
    if (rows * cols > maxSize)
    {
      std::cerr << "Matrix is too large\n";
      return 2;
    }
    matrix = fixed_matrix;
  }
  else
  {
    try
    {
      matrix = new int[rows * cols];
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Cannot allocate memory\n";
      return 2;
    }
    dynamic = matrix;
  }

  for (size_t i = 0; i < rows; ++i)
  {
    for (size_t j = 0; j < cols; ++j)
    {
      int value = 0;
      if (!(fin >> value))
      {
        std::cerr << "Invalid input\n";
        delete[] dynamic;
        return 2;
      }
      matrix[i * cols + j] = value;
    }
  }

  fin.close();
  const bool is_lower = checkLowerTriangular(matrix, rows, cols);
  processMatrix(matrix, rows, cols);

  std::ofstream fout(argv[3]);
  if (!fout.is_open())
  {
    std::cerr << "Cannot open output file\n";
    delete[] dynamic;
    return 2;
  }

  fout << std::boolalpha << is_lower << "\n";
  fout << rows << " " << cols;
  for (size_t i = 0; i < rows * cols; ++i)
  {
    fout << " " << matrix[i];
  }
  fout << "\n";
  fout.close();
  delete[] dynamic;
}
