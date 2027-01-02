#include "composite-figure.hpp"

#include <cstddef>
#include <stdexcept>

#include <base-types.hpp>
#include <clone-shape.hpp>
#include <shape.hpp>

#include "composite-utils.hpp"

double degtyarev::CompositeFigure::getArea() const
{
  return getTotalArea(*this);
}

degtyarev::rectangle_t degtyarev::CompositeFigure::getFrameRect() const
{
  return getOverallFrame(*this);
}

void degtyarev::CompositeFigure::move(point_t pos)
{
  const point_t center = getFrameRect().pos;
  move(pos.x - center.x, pos.y - center.y);
}

void degtyarev::CompositeFigure::move(double dx, double dy)
{
  for (size_t i = 0; i < size(); ++i)
  {
    if (isFirst(i))
    {
      get(i).move(dx, dy);
    }
  }
}

void degtyarev::CompositeFigure::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("k <= 0");
  }
  scaleAll(*this, getFrameRect().pos, k);
}

degtyarev::Shape* degtyarev::CompositeFigure::clone() const
{
  return detail::cloneShape(*this);
}
