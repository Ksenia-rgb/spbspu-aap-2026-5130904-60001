#include "composite-utils.hpp"

#include <cstddef>
#include <stdexcept>

#include <base-types.hpp>
#include <shape-utils.hpp>

#include "composite-shape.hpp"

double degtyarev::getTotalArea(const CompositeShape& shapes)
{
  double sum = 0.0;
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    sum += shapes.get(i).getArea();
  }
  return sum;
}

degtyarev::rectangle_t degtyarev::getOverallFrame(const CompositeShape& shapes)
{
  if (shapes.empty())
  {
    throw std::invalid_argument("empty array");
  }
  rectangle_t rec = shapes.first().getFrameRect();
  for (size_t i = 1; i < shapes.size(); ++i)
  {
    rec = unite(rec, shapes.get(i).getFrameRect());
  }
  return rec;
}

void degtyarev::scaleAll(CompositeShape& shapes, point_t point, double k)
{
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    if (shapes.isFirst(i))
    {
      scaleFromPoint(shapes.get(i), point, k);
    }
  }
}
