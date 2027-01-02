#include "ellipse.hpp"
#include <stdexcept>
#include <cmath>
#include "base-types.hpp"
#include "shape.hpp"

nosov::Ellipse::Ellipse(const point_t& pos, double a, double b):
  a_(a),
  b_(b),
  pos_(pos)
{
  if (!std::isfinite(a) || !std::isfinite(b) || a <= 0 || b <= 0)
  {
    throw std::invalid_argument("Bad Input");
  }
}

double nosov::Ellipse::getArea() const
{
  const double pi = 3.141592653589793;
  return pi * a_ * b_;
}

nosov::rectangle_t nosov::Ellipse::getFrameRect() const
{
  const double diameter_factor = 2.0;
  return {a_ * diameter_factor, b_ * diameter_factor, pos_};
}

void nosov::Ellipse::move(const point_t& pos)
{
  pos_ = pos;
}

void nosov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void nosov::Ellipse::scale(double k)
{
  if (!std::isfinite(k) || k <= 0)
  {
    throw std::invalid_argument("Bad Input");
  }
  a_ *= k;
  b_ *= k;
}

nosov::Shape* nosov::Ellipse::clone() const
{
  return new Ellipse(*this);
}
