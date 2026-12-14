#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <functional>
#include <iosfwd>

#include <shape.hpp>

namespace sumtsov
{
  void scaleAbout(Shape &shape, const point_t &target, double factor);
  void printFrame(std::ostream &out, const rectangle_t &frame);
  void printInfo(std::ostream &out, std::size_t count,
      const std::function< const Shape &(std::size_t) > &get_shape);
}

#endif
