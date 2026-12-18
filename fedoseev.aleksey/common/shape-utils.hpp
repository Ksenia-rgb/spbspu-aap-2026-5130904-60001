#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <iosfwd>
#include "shape.hpp"

namespace fedoseev
{
  rectangle_t uniteFrames(const rectangle_t& first, const rectangle_t& second);
  void printFrame(std::ostream& out, const rectangle_t& frame);
  void scaleAt(Shape& shape, const point_t& point, double factor);
}
#endif
