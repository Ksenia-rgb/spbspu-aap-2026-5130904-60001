#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include "base-types.hpp"

namespace kuryanov
{
  static double triangleArea(point_t p1, point_t p2, point_t p3)
  {
    return (std::abs((p2.x - p1.x) * (p3.y - p1.y) - (p3.x - p1.x) * (p2.y - p1.y))) / 2.0;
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
  const double minX = std::min({a_.x, b_.x, cen_.x, d_.x});
  const double maxX = std::max({a_.x, b_.x, cen_.x, d_.x});
  const double minY = std::min({a_.y, b_.y, cen_.y, d_.y});
  const double maxY = std::max({a_.y, b_.y, cen_.y, d_.y});

  const double width = maxX - minX;
  const double height = maxY - minY;
  return {width, height, {minX + width / 2, minY + height / 2}};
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
