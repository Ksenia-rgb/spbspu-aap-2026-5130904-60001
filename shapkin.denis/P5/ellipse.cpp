#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

shapkin::Ellipse::Ellipse(const point_t & center, double radiusX, double radiusY):
  center_(center),
  radiusX_(radiusX),
  radiusY_(radiusY)
{
  if (radiusX <= 0.0 || radiusY <= 0.0) {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double shapkin::Ellipse::getArea() const noexcept
{
  const double pi = std::acos(-1.0);
  return pi * radiusX_ * radiusY_;
}

shapkin::rectangle_t shapkin::Ellipse::getFrameRect() const noexcept
{
  return {2 * radiusX_, 2 * radiusY_, center_};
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
  radiusX_ *= factor;
  radiusY_ *= factor;
}
