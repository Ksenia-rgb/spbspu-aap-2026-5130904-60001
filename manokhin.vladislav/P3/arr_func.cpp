#include "arr_func.hpp"
#include <fstream>

namespace manokhin {
  void copy(const size_t size, const int *old_arr, int *new_arr)
  {
    for (const int *i = old_arr; i != size + old_arr; i++) {
      *new_arr = *i;
      new_arr++;
    }
  }

  std::ofstream &outputMatrix(std::ofstream &output, const int *arr, const size_t n, const size_t m)
  {
    size_t p = 0;
    output << n << ' ' << m;
    while (p < n * m) {
      output << ' ' << arr[p++];
    }
    return output;
  }
}