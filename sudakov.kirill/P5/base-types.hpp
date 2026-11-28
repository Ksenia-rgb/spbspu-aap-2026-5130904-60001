#ifndef SUDAKOV_P5_BASE_TYPES_HPP
#define SUDAKOV_P5_BASE_TYPES_HPP

namespace sudakov {
  struct point_t {
    double x;
    double y;
  };

  struct rectangle_t {
    double width;
    double height;
    point_t pos;
  };
}

#endif
