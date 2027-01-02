#ifndef COMPOSITE_SHAPE_UTILS_HPP
#define COMPOSITE_SHAPE_UTILS_HPP

#include "composite-shape.hpp"

namespace tretyakov
{
  void printComposite(const CompositeShape& shapes);
  void scaleComposite(CompositeShape& shapes, const point_t& center, double k);
  void printFrame(const rectangle_t& rect);
}

#endif
