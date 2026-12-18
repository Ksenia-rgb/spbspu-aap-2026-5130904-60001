#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include "base-types.hpp"
#include "shape.hpp"

namespace kuryanov
{
  static double triangleArea(point_t p1, point_t p2, point_t p3)
  {
    constexpr double half = 0.5;
    const double twice_area = (p2.x - p1.x) * (p3.y - p1.y) - (p3.x - p1.x) * (p2.y - p1.y);
    return std::abs(twice_area) * half;
  }
}

kuryanov::Concave::Concave(point_t a, point_t b, point_t center, point_t d):
  a_(a),
  b_(b),
  cen_(center),
  d_(d)
{}
double kuryanov::Concave::getArea() const
{
  return triangleArea(a_, b_, cen_) + triangleArea(a_, cen_, d_);
}

kuryanov::rectangle_t kuryanov::Concave::getFrameRect() const
{
  const double min_x = std::min({a_.x, b_.x, cen_.x, d_.x});
  const double max_x = std::max({a_.x, b_.x, cen_.x, d_.x});
  const double min_y = std::min({a_.y, b_.y, cen_.y, d_.y});
  const double max_y = std::max({a_.y, b_.y, cen_.y, d_.y});

  constexpr double half = 0.5;
  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {min_x + width * half, min_y + height * half}};
}
void kuryanov::Concave::move(double dx, double dy)
{
  a_.x += dx;
  b_.x += dx;
  cen_.x += dx;
  d_.x += dx;

  a_.y += dy;
  b_.y += dy;
  cen_.y += dy;
  d_.y += dy;
}
void kuryanov::Concave::move(point_t oth)
{
  move(oth.x - cen_.x, oth.y - cen_.y);
}
void kuryanov::Concave::scale(double k)
{
  a_.x = cen_.x + (a_.x - cen_.x) * k;
  a_.y = cen_.y + (a_.y - cen_.y) * k;

  b_.x = cen_.x + (b_.x - cen_.x) * k;
  b_.y = cen_.y + (b_.y - cen_.y) * k;

  d_.x = cen_.x + (d_.x - cen_.x) * k;
  d_.y = cen_.y + (d_.y - cen_.y) * k;
}
kuryanov::Shape* kuryanov::Concave::clone() const
{
  return new Concave(*this);
}
