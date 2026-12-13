#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>

namespace borisov
{
  const int max_fixed_size = 10000;
  const int fixed_mode = 1;
  const int dynamic_mode = 2;
  const int invalid_arguments = 1;
  const int invalid_matrix = 2;

  bool isSaddlePoint(const int* data, int rows, int cols, int row, int col)
  {
    const int value = data[row * cols + col];
    for (int j = 0; j < cols; ++j)
    {
      if (data[row * cols + j] < value)
      {
        return false;
      }
    }
    for (int i = 0; i < rows; ++i)
    {
      if (data[i * cols + col] > value)
      {
        return false;
      }
    }
    return true;
  }

  int countSaddlePoints(const int* data, int rows, int cols)
  {
    int count = 0;
    for (int i = 0; i < rows; ++i)
    {
      for (int j = 0; j < cols; ++j)
      {
        if (isSaddlePoint(data, rows, cols, i, j))
        {
          ++count;
        }
      }
    }
    return count;
  }

  bool processMatrix(int* data, int rows, int cols, std::istream& in, std::ostream& out)
  {
    const std::size_t size = static_cast< std::size_t >(rows) * static_cast< std::size_t >(cols);
    for (std::size_t i = 0; i < size; ++i)
    {
      if (!(in >> data[i]))
      {
        return false;
      }
    }
    out << countSaddlePoints(data, rows, cols) << "\n";
    return true;
  }
}

int main()
{
  int mode = 0;
  std::string input_name;
  std::string output_name;
  if (!(std::cin >> mode >> input_name >> output_name))
  {
    std::cerr << "usage: num input output\n";
    return borisov::invalid_arguments;
  }
  if ((mode != borisov::fixed_mode) && (mode != borisov::dynamic_mode))
  {
    std::cerr << "first parameter must be 1 or 2\n";
    return borisov::invalid_arguments;
  }

  std::ifstream input(input_name);
  std::ofstream output(output_name);
  int rows = 0;
  int cols = 0;
  if (!(input >> rows >> cols) || (rows < 0) || (cols < 0) || !output)
  {
    std::cerr << "invalid matrix\n";
    return borisov::invalid_matrix;
  }

  const std::size_t size = static_cast< std::size_t >(rows) * static_cast< std::size_t >(cols);
  bool success = false;
  if (mode == borisov::fixed_mode)
  {
    if (size > borisov::max_fixed_size)
    {
      std::cerr << "matrix is too large\n";
      return borisov::invalid_matrix;
    }
    int matrix[borisov::max_fixed_size] = {};
    success = borisov::processMatrix(matrix, rows, cols, input, output);
  }
  else
  {
    const std::unique_ptr< int[] > matrix = std::make_unique< int[] >(size);
    success = borisov::processMatrix(matrix.get(), rows, cols, input, output);
  }
  if (!success)
  {
    std::cerr << "invalid matrix\n";
    return borisov::invalid_matrix;
  }
  return 0;
}
