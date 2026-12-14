#include "ellipse.hpp"

#include <stdexcept>

benzer::Ellipse::Ellipse(double radiusX, double radiusY, const point_t& position):
  radiusX_(radiusX),
  radiusY_(radiusY),
  position_(position)
{
  if (radiusX <= 0.0 || radiusY <= 0.0)
  {
    throw std::invalid_argument("Invalid ellipse dimensions");
  }
}

double benzer::Ellipse::getArea() const
{
  return 3.14159265358979323846 * radiusX_ * radiusY_;
}

benzer::rectangle_t benzer::Ellipse::getFrameRect() const
{
  return {2.0 * radiusX_, 2.0 * radiusY_, position_};
}

void benzer::Ellipse::move(const point_t& point)
{
  position_ = point;
}

void benzer::Ellipse::move(double dx, double dy)
{
  position_.x += dx;
  position_.y += dy;
}

void benzer::Ellipse::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  radiusX_ *= coefficient;
  radiusY_ *= coefficient;
}
