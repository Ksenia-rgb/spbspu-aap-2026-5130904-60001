#ifndef ARR_FUNC_HPP
#define ARR_FUNC_HPP
#include <iostream>

namespace manokhin {
  void copy(const size_t size, const int *old_arr, int *new_arr);
  std::ofstream &outputMatrix(std::ofstream &output, const int *arr, const size_t n, const size_t m);
}


#endif
