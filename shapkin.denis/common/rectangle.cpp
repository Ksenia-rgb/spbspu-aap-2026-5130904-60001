#include "rectangle.hpp"
#include <cstdlib>
#include <new>
#include <stdexcept>

shapkin::Rectangle::Rectangle(double width, double height, const point_t & center):
  width_(width),
  height_(height),
  center_(center)
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

shapkin::Shape * shapkin::Rectangle::clone() const
{
  void * const memory = std::malloc(sizeof(Rectangle));
  if (memory == nullptr) {
    throw std::bad_alloc();
  }
  return new (memory) Rectangle(*this);
}

double shapkin::Rectangle::getArea() const noexcept
{
  return width_ * height_;
}

shapkin::rectangle_t shapkin::Rectangle::getFrameRect() const noexcept
{
  return {width_, height_, center_};
}

void shapkin::Rectangle::move(const point_t & point) noexcept
{
  center_ = point;
}

void shapkin::Rectangle::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void shapkin::Rectangle::scale(double factor) noexcept
{
  width_ *= factor;
  height_ *= factor;
}
