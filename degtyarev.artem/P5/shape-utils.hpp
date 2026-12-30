#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>

#include "shape.hpp"

namespace degtyarev
{
  double getTotalArea(const Shape* const* arr, size_t size);
  rectangle_t getOverallFrame(const Shape* const* arr, size_t size);
  void scaleFromPoint(Shape& shape, point_t point, double k);
  void scaleAll(Shape* const* arr, size_t size, point_t point, double k);
}

#endif
