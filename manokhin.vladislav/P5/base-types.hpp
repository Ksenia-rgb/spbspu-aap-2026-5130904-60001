#pragma once
#include <cstddef>
#include <stdexcept>

namespace manokhin {
  struct point_t {
    double x, y;
  };

  struct rectangle_t {
    double width, height;
    point_t pos;
  };
}