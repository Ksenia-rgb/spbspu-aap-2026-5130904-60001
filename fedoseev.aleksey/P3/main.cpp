#include <iostream>
#include <fstream>
#include <cstdlib>
namespace fedoseev
{
  void processMatrix(int* matrix, size_t rows, size_t cols)
  {
    int k = 1;
    size_t top = 0;
    size_t bottom = rows - 1;
    size_t left = 0;
    size_t right = cols - 1;
    while (top <= bottom && left <= right)
    {
      for (size_t i = bottom; i > top; --i)
      {
        matrix[i * cols + left] -= k;
        ++k;
      }
      ++left;
      for (size_t i = left; i <= right; ++i)
      {
        matrix[top * cols + i] -= k;
        ++k;
      }
      ++top;
      if (top <= bottom)
      {
        for (size_t i = top; i <= bottom; ++i)
        {
          matrix[i * cols + right] -= k;
          ++k;
        }
        --right;
      }
      if (left <= right)
      {
        for (size_t i = right; i > left; --i)
        {
          matrix[cols * bottom + i] -= k;
          ++k;
        }
        --bottom;
      }
    }
  }
  bool checkLowerTriangular(const int* matrix, size_t rows, size_t cols)
  {
    for (size_t i = 0; i < rows; ++i)
    {
      for (size_t j = i + 1; j < cols; ++j)
      {
        if (matrix[i * cols + j] != 0)
        {
          return false;
        }
      }
    }
    return true;
  }
}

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

  long num = 0;
  try
  {
    num = std::strtol(argv[1], nullptr, 10);
    if (num > 2 || num < 1)
    {
      std::cerr << "First parameter is out of range\n";
      return 1;
    }
  }
  catch (...)
  {
    std::cerr << "First parametr is not a number\n";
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
  if (rows == 0 || cols == 0)
  {
    std::ofstream fout(argv[3]);
    if (!fout.is_open())
    {
      std::cerr << "Cannot open output file\n";
      return 2;
    }
    fout << "0 0\n";
    return 0;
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
    matrix = new int[rows * cols];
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

  fout << rows << " " << cols << " ";
  std::cout << std::boolalpha;
  std::cout << is_lower << "\n";
  std::cout << std::noboolalpha;

  std::cout << matrix[0];
  fout << matrix[0];
  for (size_t i = 1; i < rows * cols; ++i)
  {
    fout << " " << matrix[i];
    std::cout << " " << matrix[i];
  }
  fout << "\n";
  std::cout << "\n";
  fout.close();
  delete[] dynamic;
}
