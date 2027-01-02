#include "rubber.hpp"
#include <cmath>
#include <stdexcept>

peshkov::Rubber::Rubber(const point_t& outer, double outer_radius, const point_t& inner, double inner_radius):
  outer_(outer),
  outer_radius_(outer_radius),
  inner_(inner),
  inner_radius_(inner_radius)
{
  const double distance = std::hypot(outer.x - inner.x, outer.y - inner.y);
  const bool valid_radii = std::isfinite(outer_radius) && std::isfinite(inner_radius) && inner_radius > 0;
  if (!valid_radii || !std::isfinite(distance) || distance <= 0 || distance + inner_radius > outer_radius) {
    throw std::invalid_argument("Invalid rubber");
  }
}

double peshkov::Rubber::getArea() const
{
  return std::acos(-1.0) * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

peshkov::rectangle_t peshkov::Rubber::getFrameRect() const
{
  const double diameter = outer_radius_ + outer_radius_;
  return {diameter, diameter, outer_};
}

void peshkov::Rubber::move(const point_t& pos)
{
  move(pos.x - inner_.x, pos.y - inner_.y);
}

void peshkov::Rubber::move(double dx, double dy)
{
  outer_.x += dx;
  outer_.y += dy;
  inner_.x += dx;
  inner_.y += dy;
}

void peshkov::Rubber::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  outer_.x = inner_.x + (outer_.x - inner_.x) * factor;
  outer_.y = inner_.y + (outer_.y - inner_.y) * factor;
  outer_radius_ *= factor;
  inner_radius_ *= factor;
}
