#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include <cstddef>

namespace sharov {
  long long getMinAntiDiagonalSum(const long long *data, std::size_t rows, std::size_t columns);
  void addWaveLayerIncrements(long long *data, std::size_t rows, std::size_t columns);
}

#endif
