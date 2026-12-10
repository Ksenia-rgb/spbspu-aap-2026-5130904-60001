#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

Rubber::Rubber(const point_t& outer, double outerRadius, const point_t& inner, double innerRadius):
  outer_(outer), outerRadius_(outerRadius), inner_(inner), innerRadius_(innerRadius)
{
  const double distance = std::hypot(outer.x - inner.x, outer.y - inner.y);
  if (!std::isfinite(distance) || !std::isfinite(outerRadius) || !std::isfinite(innerRadius) ||
      innerRadius <= 0 || distance <= 0 || distance + innerRadius > outerRadius) {
    throw std::invalid_argument("Invalid rubber");
  }
}

double Rubber::getArea() const
{
  return std::acos(-1.0) * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

rectangle_t Rubber::getFrameRect() const
{
  return {2.0 * outerRadius_, 2.0 * outerRadius_, outer_};
}

void Rubber::move(const point_t& pos)
{
  move(pos.x - inner_.x, pos.y - inner_.y);
}

void Rubber::move(double dx, double dy)
{
  outer_.x += dx;
  outer_.y += dy;
  inner_.x += dx;
  inner_.y += dy;
}

void Rubber::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  outer_.x = inner_.x + (outer_.x - inner_.x) * factor;
  outer_.y = inner_.y + (outer_.y - inner_.y) * factor;
  outerRadius_ *= factor;
  innerRadius_ *= factor;
}
