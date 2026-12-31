#include "ellipse.hpp"
#include <cmath>
#include <cstdlib>
#include <new>
#include <stdexcept>

shapkin::Ellipse::Ellipse(const point_t & center, double radius_x, double radius_y):
  center_(center),
  radius_x_(radius_x),
  radius_y_(radius_y)
{
  if (radius_x <= 0.0 || radius_y <= 0.0) {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

shapkin::Shape * shapkin::Ellipse::clone() const
{
  void * const memory = std::malloc(sizeof(Ellipse));
  if (memory == nullptr) {
    throw std::bad_alloc();
  }
  return new (memory) Ellipse(*this);
}

double shapkin::Ellipse::getArea() const noexcept
{
  const double pi = std::acos(-1.0);
  return pi * radius_x_ * radius_y_;
}

shapkin::rectangle_t shapkin::Ellipse::getFrameRect() const noexcept
{
  return {2 * radius_x_, 2 * radius_y_, center_};
}

void shapkin::Ellipse::move(const point_t & point) noexcept
{
  center_ = point;
}

void shapkin::Ellipse::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void shapkin::Ellipse::scale(double factor) noexcept
{
  radius_x_ *= factor;
  radius_y_ *= factor;
}
