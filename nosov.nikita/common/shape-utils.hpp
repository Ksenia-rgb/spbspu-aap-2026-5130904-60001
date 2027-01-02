#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace nosov
{
  bool readScale(std::istream& input, point_t& pos, double& factor);
  void printShapes(const Shape* const* shapes, std::size_t count);
  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& pos, double k);
  rectangle_t getFrameRect(const Shape* const* shapes, std::size_t count);
}

#endif
