#include "composite-shape-utils.hpp"
#include "composite-shape.hpp"
#include "../common/base-types.hpp"
#include "../common/shape-utils.hpp"

void nosov::printShapes(const CompositeShape& shapes)
{
  printShapes(shapes.data(), shapes.size());
}

void nosov::scaleShapes(CompositeShape& shapes, const point_t& pos, double k)
{
  scaleShapes(shapes.data(), shapes.size(), pos, k);
}

nosov::rectangle_t nosov::getFrameRect(const CompositeShape& shapes)
{
  return getFrameRect(shapes.data(), shapes.size());
}
