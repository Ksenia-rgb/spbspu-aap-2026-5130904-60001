#include "rectangle.hpp"
#include <stdexcept>

nosov::Rectangle::Rectangle(const point_t& pos, double width, double height):
  width_(width),
  height_(height),
  pos_(pos)
{
  if (width <= 0 || height <= 0)
  {
    throw std::invalid_argument("Bad Input");
  }
}

double nosov::Rectangle::getArea() const
{
  return width_ * height_;
}

nosov::rectangle_t nosov::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void nosov::Rectangle::move(const point_t& pos)
{
  pos_ = pos;
}

void nosov::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void nosov::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Bad Input");
  }
  width_ *= k;
  height_ *= k;
}
