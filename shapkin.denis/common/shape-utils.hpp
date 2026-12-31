#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include "shape.hpp"

namespace shapkin {
  void scaleAbout(Shape & shape, const point_t & point, double factor) noexcept;
  rectangle_t getCommonFrame(const Shape * const * shapes, size_t count) noexcept;
  void printFrame(const rectangle_t & frame);
  void printShape(const Shape & shape, size_t number);
}

#endif
