#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

namespace
{
  void checkPositive(double value)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle dimensions");
    }
  }

  void checkPoint(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Invalid point coordinates");
    }
  }

  void checkFactor(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling factor");
    }
  }
}

Rectangle::Rectangle(point_t pos, double width, double height)
{
  checkPoint(pos);
  checkPositive(width);
  checkPositive(height);

  rectangle_.pos = pos;
  rectangle_.width = width;
  rectangle_.height = height;
}

Rectangle::Rectangle(rectangle_t rectangle) :
  Rectangle(rectangle.pos, rectangle.width, rectangle.height)
{}

double Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}

rectangle_t Rectangle::getFrameRect() const
{
  return rectangle_;
}

void Rectangle::move(point_t pos)
{
  checkPoint(pos);
  rectangle_.pos = pos;
}

void Rectangle::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Invalid displacement");
  }

  rectangle_.pos.x += dx;
  rectangle_.pos.y += dy;
}

void Rectangle::scale(double factor)
{
  checkFactor(factor);

  rectangle_.width *= factor;
  rectangle_.height *= factor;
}
