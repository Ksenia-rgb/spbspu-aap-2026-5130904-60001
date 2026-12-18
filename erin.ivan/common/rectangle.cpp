#include "rectangle.hpp"
#include <stdexcept>

erin::Rectangle::Rectangle(const point_t &pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if (!(width > 0.0 && height > 0.0))
  {
    throw std::invalid_argument("Invalid rectangle size");
  }
}

erin::Shape *erin::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double erin::Rectangle::getArea() const
{
  return width_ * height_;
}

erin::rectangle_t erin::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void erin::Rectangle::move(const point_t &pos)
{
  pos_ = pos;
}

void erin::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void erin::Rectangle::scale(double k)
{
  if (!(k > 0.0))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  width_ *= k;
  height_ *= k;
}
