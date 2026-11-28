#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "shape.hpp"

namespace degtyarev
{
  void printFrame(const rectangle_t& rect);
  void scaleFromPoint(Shape& shape, point_t point, double k);
  rectangle_t unite(const rectangle_t& lhs, const rectangle_t& rhs);
}

#endif
