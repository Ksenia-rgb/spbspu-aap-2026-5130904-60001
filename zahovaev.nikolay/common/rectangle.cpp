#include "rectangle.hpp"
#include <stdexcept>

Rectangle::Rectangle(point_t center, double width, double height):
  rectangle_({0, 0})
{
  rectangle_ = {center, width, height};
}

Rectangle::Rectangle(Rectangle& rhs):
  rectangle_(rhs.rectangle_);
{}

Rectangle* Rectangle::clone() const
{
  return new Rectangle(*this);
}

double Rectangle::getArea() const
{
  return rectangle_.width * rectangle_.height;
}

rectangle_t Rectangle::getFrameRect() const
{
  return rectangle_;
}

void Rectangle::move(point_t new_center)
{
  rectangle_.pos = new_center;
}

void Rectangle::moveFor(double x, double y)
{
  rectangle_.pos = {rectangle_.pos.x + x, rectangle_.pos.y + y};
}

void Rectangle::scale(double k)
{
  rectangle_.width *=k;
  rectangle_.height *=k;
}

point_t Rectangle::getCenter() const
{
  return rectangle_.pos;
}
