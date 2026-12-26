#include "array.hpp"
#include "variants.hpp"

#include <limits>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>

namespace degtyarev
{
  constexpr size_t max_fixed_size = 10000;
}

int main(int argc, char *argv[])
{
  const int arg_count = 4;
  const int input_index = 2;
  const int output_index = 3;
  const int file_error = 2;

  if (argc < arg_count)
  {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  if (argc > arg_count)
  {
    std::cerr << "Too many arguments\n";
    return 1;
  }
  if (!*argv[1] || argv[1][1] != '\0' || (*argv[1] != '1' && *argv[1] != '2'))
  {
    std::cerr << "First parameter isnt a number or out of range\n";
    return 1;
  }

  std::ifstream in(argv[input_index]);
  size_t rows = 0, cols = 0;
  if (!in || !(in >> rows >> cols) || (rows == 0 && cols != 0) || (cols == 0 && rows != 0))
  {
    std::cerr << "Error reading file\n";
    return file_error;
  }
  if (cols != 0 && rows > std::numeric_limits< size_t >::max() / sizeof(int) / cols)
  {
    std::cerr << "Matrix is too big\n";
    return file_error;
  }
  const size_t size = rows * cols;

  int fixed_arr[degtyarev::max_fixed_size] = {};
  int *dynamic_arr = nullptr;
  int *arr = nullptr;
  switch (*argv[1])
  {
  case '1':
  {
    if (size > degtyarev::max_fixed_size)
    {
      std::cerr << "Matrix is too big\n";
      return file_error;
    }
    arr = fixed_arr;
    break;
  }

  case '2':
  {
    dynamic_arr = reinterpret_cast< int * >(malloc(size * sizeof(int)));
    if (dynamic_arr == nullptr && size != 0)
    {
      std::cerr << "Memory allocation error\n";
      return file_error;
    }
    arr = dynamic_arr;
    break;
  }
  }

  if (!degtyarev::readArray(in, arr, size))
  {
    std::cerr << "Error reading file\n";
    free(dynamic_arr);
    return file_error;
  }

  std::ofstream out(argv[output_index]);
  if (!out)
  {
    std::cerr << "Cannot open output file\n";
    free(dynamic_arr);
    return file_error;
  }
  out << degtyarev::countDifCols(arr, rows, cols) << " " << degtyarev::maxSumDiag(arr, rows, cols) << '\n';

  free(dynamic_arr);
  return 0;
}
