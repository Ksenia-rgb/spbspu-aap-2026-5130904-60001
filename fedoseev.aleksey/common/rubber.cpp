#include "rubber.hpp"
#include <stdexcept>
#include <cmath>

fedoseev::Rubber::Rubber(
    const point_t& inner_center, double inner_radius, const point_t& outer_center, double outer_radius):
  inner_center_(inner_center),
  inner_radius_(inner_radius),
  outer_center_(outer_center),
  outer_radius_(outer_radius)
{
  const double dx = outer_center_.x - inner_center_.x;
  const double dy = outer_center_.y - inner_center_.y;
  const double distance = std::sqrt(dx * dx + dy * dy);
  if (!(inner_radius > 0.0) || !(distance > 0.0) || !(distance + inner_radius < outer_radius))
  {
    throw std::invalid_argument("Rubber: invalid circles");
  }
}
fedoseev::Shape* fedoseev::Rubber::clone() const
{
  return new Rubber(*this);
}
double fedoseev::Rubber::getArea() const
{
  const double pi = 3.1415;
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}
fedoseev::rectangle_t fedoseev::Rubber::getFrameRect() const
{
  fedoseev::rectangle_t temp{outer_radius_ * 2, outer_radius_ * 2, outer_center_};
  return temp;
}
void fedoseev::Rubber::move(const point_t& point)
{
  const double dx = outer_center_.x - inner_center_.x;
  const double dy = outer_center_.y - inner_center_.y;
  inner_center_ = point;
  outer_center_.x = inner_center_.x + dx;
  outer_center_.y = inner_center_.y + dy;
}
void fedoseev::Rubber::move(double dx, double dy)
{
  outer_center_.x += dx;
  outer_center_.y += dy;
  inner_center_.x += dx;
  inner_center_.y += dy;
}
void fedoseev::Rubber::scale(double factor)
{
  if (!(factor > 0))
  {
    throw std::invalid_argument("Rubber: invalid scale factor");
  }
  inner_radius_ *= factor;
  outer_radius_ *= factor;
  outer_center_.x = inner_center_.x + (outer_center_.x - inner_center_.x) * factor;
  outer_center_.y = inner_center_.y + (outer_center_.y - inner_center_.y) * factor;
}
