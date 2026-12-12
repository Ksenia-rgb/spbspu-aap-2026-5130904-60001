#ifndef COMPOSITE_SHAPE_UTILS_HPP
#define COMPOSITE_SHAPE_UTILS_HPP

#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace nosov
{
  void printShapes(const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, const point_t& pos, double k);
  rectangle_t getFrameRect(const CompositeShape& shapes);
}

#endif
