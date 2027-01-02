#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>

#include "base-types.hpp"
#include "shape.hpp"

namespace degtyarev
{
  std::ostream& printFrame(std::ostream& out, const rectangle_t& rect);
  std::ostream& printShape(std::ostream& out, const Shape& shape);
  void scaleFromPoint(Shape& shape, point_t point, double k);
  rectangle_t makeFrame(point_t left_bottom, point_t right_top) noexcept;
  rectangle_t unite(const rectangle_t& lhs, const rectangle_t& rhs) noexcept;
  double getTotalArea(const Shape* const* arr, size_t size);
  rectangle_t getOverallFrame(const Shape* const* arr, size_t size);
  void scaleAll(Shape* const* arr, size_t size, point_t point, double k);
}

#endif
