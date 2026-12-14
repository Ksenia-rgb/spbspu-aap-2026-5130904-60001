#include "rectangle.hpp"

#include <stdexcept>

benzer::Rectangle::Rectangle(double width, double height, const point_t& position):
  width_(width),
  height_(height),
  position_(position)
{
  if (width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

double benzer::Rectangle::getArea() const
{
  return width_ * height_;
}

benzer::rectangle_t benzer::Rectangle::getFrameRect() const
{
  return {width_, height_, position_};
}

void benzer::Rectangle::move(const point_t& point)
{
  position_ = point;
}

void benzer::Rectangle::move(double dx, double dy)
{
  position_.x += dx;
  position_.y += dy;
}

void benzer::Rectangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  width_ *= coefficient;
  height_ *= coefficient;
}
