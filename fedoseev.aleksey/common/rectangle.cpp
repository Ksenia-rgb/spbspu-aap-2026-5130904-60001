#include "rectangle.hpp"
#include <stdexcept>

fedoseev::Rectangle::Rectangle(const point_t& center, double width, double height):
  rect_{width, height, center}
{
  if (!(width >= 0) || !(height >= 0))
  {
    throw std::invalid_argument("Invalid parameters for Rectangle");
  }
}
fedoseev::Shape* fedoseev::Rectangle::clone() const
{
  return new Rectangle(*this);
}
double fedoseev::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

fedoseev::rectangle_t fedoseev::Rectangle::getFrameRect() const
{
  return rect_;
}

void fedoseev::Rectangle::move(const point_t& point)
{
  rect_.pos = point;
}

void fedoseev::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void fedoseev::Rectangle::scale(double factor)
{
  if (!(factor >= 0))
  {
    throw std::invalid_argument("Rectangle: invalid scale factor");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}
