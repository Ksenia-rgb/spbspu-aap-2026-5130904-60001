#include "matrix-io.hpp"
#include "matrix.hpp"
#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char* const* const argv)
{
  const int arguments_count = 4;
  const int input_index = 2;
  const int output_index = 3;
  const int processing_error = 2;
  if (argc != arguments_count)
  {
    std::cerr << "Wrong number of arguments\n";
    return 1;
  }
  const char* const mode = argv[1];
  if ((mode[0] != '1' && mode[0] != '2') || mode[1] != '\0')
  {
    std::cerr << "First parameter is wrong\n";
    return 1;
  }
  try
  {
    std::ifstream in(argv[input_index]);
    if (!in)
    {
      throw std::runtime_error("Can not open input file");
    }
    int rows = 0;
    int cols = 0;
    if (!(in >> rows >> cols) || rows < 0 || cols < 0)
    {
      throw std::runtime_error("Can not read matrix size");
    }
    nosov::FixedStorage storage{};
    nosov::Matrix matrix = mode[0] == '1' ? nosov::Matrix(storage, rows, cols) : nosov::Matrix(nullptr, rows, cols);
    nosov::readMatrix(in, matrix);
    const std::size_t column = nosov::findSeriesColumn(matrix);
    nosov::fillIncreasingWave(matrix);

    std::ofstream out(argv[output_index]);
    if (!out)
    {
      throw std::runtime_error("Can not open output file");
    }
    nosov::writeMatrix(out, matrix);
    out << column << '\n';
    out.close();
    if (!out)
    {
      throw std::runtime_error("Can not write result");
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return processing_error;
  }
  return 0;
}
