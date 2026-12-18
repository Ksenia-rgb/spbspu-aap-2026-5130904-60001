#include "rectangle.hpp"
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

kuryanov::Rectangle::Rectangle(double width, double height, point_t center):
  rect_{width, height, center}
{
  if (width <= 0 || height <= 0)
  {
    throw std::logic_error("Invalid rectangle size");
  }
}
double kuryanov::Rectangle::getArea() const
{
  return rect_.height * rect_.width;
}
kuryanov::rectangle_t kuryanov::Rectangle::getFrameRect() const
{
  return rect_;
}
void kuryanov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}
void kuryanov::Rectangle::move(point_t oth)
{
  rect_.pos.x = oth.x;
  rect_.pos.y = oth.y;
}
void kuryanov::Rectangle::scale(double k)
{
  rect_.height *= k;
  rect_.width *= k;
}
kuryanov::Shape* kuryanov::Rectangle::clone() const
{
  return new Rectangle(*this);
}
