#ifndef COMPOSITE_UTILS_HPP
#define COMPOSITE_UTILS_HPP

#include <base-types.hpp>

#include "composite-shape.hpp"

namespace degtyarev
{
  double getTotalArea(const CompositeShape& shapes);
  rectangle_t getOverallFrame(const CompositeShape& shapes);
  void scaleAll(CompositeShape& shapes, point_t point, double k);
}

#endif
