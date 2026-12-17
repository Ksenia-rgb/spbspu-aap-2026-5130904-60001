#include "rectangle.hpp"

voronova::Rectangle::Rectangle(const point_t &pos, double width, double height):
  rect_{width, height, pos}
{}

double voronova::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

voronova::rectangle_t voronova::Rectangle::getFrameRect() const
{
  return rect_;
}

void voronova::Rectangle::move(const point_t &point)
{
  rect_.pos = point;
}

void voronova::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void voronova::Rectangle::scale(double k)
{
  rect_.width *= k;
  rect_.height *= k;
}
voronova::Shape* voronova::Rectangle::clone() const
{
  return new voronova::Rectangle(*this);
}
