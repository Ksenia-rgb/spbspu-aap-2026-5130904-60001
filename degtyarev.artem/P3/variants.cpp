#include "variants.hpp"

#include <cstddef>
#include <algorithm>
#include <limits>

namespace degtyarev
{
  size_t countDifCols(const int *arr, size_t rows, size_t cols)
  {
    size_t cnt_cols = 0;
    for (size_t i = 0; i < cols; ++i)
    {
      int flag = 0;
      for (size_t j = i + cols; j < rows * cols; j = j + cols)
      {
        if (arr[j] == arr[j - cols])
        {
          flag = 1;
          break;
        }
      }
      if (flag == 0)
      {
        ++cnt_cols;
      }
    }
    return cnt_cols;
  }

  int maxSumDiag(const int *arr, size_t rows, size_t cols)
  {
    const size_t n = std::min(rows, cols);
    if (n <= 1)
    {
      return 0;
    }

    int mx_sumd = std::numeric_limits< int >::min();
    for (size_t i = 1; i < n; ++i)
    {
      int cnt = arr[i];
      int cnt1 = arr[i * cols];
      for (size_t j = 1; j <= n - 1 - i; ++j)
      {
        cnt += arr[i + (cols + 1) * j];
        cnt1 += arr[i * cols + (cols + 1) * j];
      }
      mx_sumd = std::max(mx_sumd, std::max(cnt, cnt1));
    }
    return mx_sumd;
  }
}
