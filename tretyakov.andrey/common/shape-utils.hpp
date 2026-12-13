#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include "shape.hpp"
#include "../P6/composite-shape.hpp"

namespace tretyakov
{
  void printShapes(Shape** shapes, size_t count);
  void scaleAll(Shape** shapes, size_t count, const point_t& center, double k);
  double getTotalArea(Shape** shapes, size_t count);
  void deleteShapes(Shape** shapes, size_t count);
  void printComposite(const CompositeShape& shapes);
  void scaleComposite(CompositeShape& shapes, const point_t& center, double k);
  void printFrame(const rectangle_t& rect);
}

#endif
