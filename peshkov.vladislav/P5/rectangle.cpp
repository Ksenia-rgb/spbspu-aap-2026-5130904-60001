#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(const point_t& pos, double width, double height):
  pos_(pos), width_(width), height_(height)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(width) ||
      !std::isfinite(height) || width <= 0 || height <= 0) {
    throw std::invalid_argument("Invalid rectangle");
  }
}

double Rectangle::getArea() const
{
  return width_ * height_;
}

rectangle_t Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void Rectangle::move(const point_t& pos)
{
  move(pos.x - pos_.x, pos.y - pos_.y);
}

void Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  width_ *= factor;
  height_ *= factor;
}
