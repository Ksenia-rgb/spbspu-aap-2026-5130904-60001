#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <new>
#include <string>

#include "matrix-io.hpp"
#include "variants.hpp"

namespace {
  constexpr std::size_t MAX_ELEMENT_COUNT = 10000;
  constexpr int ARGUMENT_COUNT = 4;
  constexpr int SUCCESS_CODE = 0;
  constexpr int ARGUMENT_ERROR_CODE = 1;
  constexpr int DATA_ERROR_CODE = 2;
}

int main(int argc, char *argv[])
{
  if (argc != ARGUMENT_COUNT) {
    std::cerr << "usage: " << argv[0] << " num input output\n";
    return ARGUMENT_ERROR_CODE;
  }
  const bool is_fixed = std::strcmp(argv[1], "1") == 0;
  const bool is_dynamic = std::strcmp(argv[1], "2") == 0;
  if (!is_fixed && !is_dynamic) {
    std::cerr << "argument error: first parameter must be 1 or 2\n";
    return ARGUMENT_ERROR_CODE;
  }
  std::ifstream input(argv[2]);
  if (!input.is_open()) {
    std::cerr << "input error: cannot open file '" << argv[2] << "'\n";
    return DATA_ERROR_CODE;
  }
  std::size_t rows = 0;
  std::size_t columns = 0;
  sharov::readMatrixSize(input, rows, columns);
  if (!input) {
    std::cerr << "input error: cannot read matrix dimensions\n";
    return DATA_ERROR_CODE;
  }
  if (columns != 0 && rows > SIZE_MAX / columns) {
    std::cerr << "input error: matrix dimensions are too big\n";
    return DATA_ERROR_CODE;
  }
  const std::size_t element_count = rows * columns;
  if (is_fixed && element_count > MAX_ELEMENT_COUNT) {
    std::cerr << "input error: matrix element count exceeds the fixed array capacity\n";
    return DATA_ERROR_CODE;
  }

  long long fixed_data[MAX_ELEMENT_COUNT] = {};
  long long *dynamic_data = nullptr;
  if (is_dynamic) {
    dynamic_data = new (std::nothrow) long long[element_count];
    if (dynamic_data == nullptr) {
      std::cerr << "memory error: cannot allocate memory for the matrix\n";
      return DATA_ERROR_CODE;
    }
  }
  long long *const data = is_dynamic ? dynamic_data : fixed_data;

  sharov::readMatrix(input, data, element_count);
  if (!input) {
    std::cerr << "input error: not enough numbers to fill the matrix\n";
    delete[] dynamic_data;
    return DATA_ERROR_CODE;
  }
  input >> std::ws;
  if (input.peek() != std::char_traits< char >::eof()) {
    std::cerr << "input error: file contains extra numbers\n";
    delete[] dynamic_data;
    return DATA_ERROR_CODE;
  }

  std::ofstream output(argv[3]);
  if (!output.is_open()) {
    std::cerr << "output error: cannot open file '" << argv[3] << "'\n";
    delete[] dynamic_data;
    return DATA_ERROR_CODE;
  }
  output << sharov::getMinAntiDiagonalSum(data, rows, columns) << '\n';
  sharov::addWaveLayerIncrements(data, rows, columns);
  sharov::writeMatrix(output, data, rows, columns);
  if (!output) {
    std::cerr << "output error: cannot write results to '" << argv[3] << "'\n";
    delete[] dynamic_data;
    return DATA_ERROR_CODE;
  }
  delete[] dynamic_data;
  return SUCCESS_CODE;
}
