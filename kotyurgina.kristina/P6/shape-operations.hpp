#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include <iostream>
#include "../common/base-types.hpp"

namespace kotyurgina
{
  class CompositeShape;

  double getTotalArea(const CompositeShape& shapes);
  rectangle_t getTotalFrameRect(const CompositeShape& shapes);
  void printShapes(std::ostream& output, const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, const point_t& pos, double factor);
}

#endif
