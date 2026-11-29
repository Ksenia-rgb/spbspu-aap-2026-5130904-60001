#include "rectangle.hpp"
#include "base-types.hpp"
#include <stdexcept>


kuryanov::Rectangle::Rectangle(double width, double height, point_t center):
  rect {width, height, center}
{
  if (width <= 0 || height <= 0) {
    throw std::logic_error("Invalid rectangle size");
  }
}
double kuryanov::Rectangle::getArea() const
{
  return rect.height * rect.width;
}
kuryanov::rectangle_t kuryanov::Rectangle::getFrameRect() const
{
  return rect;
}
void kuryanov::Rectangle::move(double dx, double dy)
{
  rect.pos.x += dx;
  rect.pos.y += dy;
}
void kuryanov::Rectangle::move(point_t oth)
{
  rect.pos.x = oth.x;
  rect.pos.y = oth.y;
}
void kuryanov::Rectangle::scale(double k)
{
  rect.height *= k;
  rect.width *= k;
}
