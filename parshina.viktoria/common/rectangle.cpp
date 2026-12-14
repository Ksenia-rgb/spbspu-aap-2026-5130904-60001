#include "rectangle.hpp"
#include <stdexcept>

parshina::Rectangle::Rectangle(const rectangle_t & rect):
  rect_(rect)
{
  if (rect_.width <= 0.0 || rect_.height <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle");
  }
}

parshina::Shape * parshina::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double parshina::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

parshina::rectangle_t parshina::Rectangle::getFrameRect() const
{
  return rect_;
}

void parshina::Rectangle::move(const point_t & pos)
{
  rect_.pos = pos;
}

void parshina::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void parshina::Rectangle::scale(double coef)
{
  if (coef <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }
  rect_.width *= coef;
  rect_.height *= coef;
}
