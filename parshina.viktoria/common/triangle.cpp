#include "triangle.hpp"
#include <algorithm>
#include <stdexcept>

parshina::Triangle::Triangle(const point_t & a, const point_t & b, const point_t & c):
  a_(a),
  b_(b),
  c_(c)
{
  const double area = getArea();

  if (area <= 0.0)
  {
    throw std::invalid_argument("Invalid triangle");
  }
}

parshina::Shape * parshina::Triangle::clone() const
{
  return new Triangle(*this);
}

double parshina::Triangle::getArea() const
{
  const double area = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  const double area_divisior = 2.0;

  if (area < 0.0)
  {
    return -area / area_divisior;
  }

  return area / area_divisior;
}

parshina::rectangle_t parshina::Triangle::getFrameRect() const
{
  const double min_x = std::min(a_.x, std::min(b_.x, c_.x));
  const double max_x = std::max(a_.x, std::max(b_.x, c_.x));
  const double min_y = std::min(a_.y, std::min(b_.y, c_.y));
  const double max_y = std::max(a_.y, std::max(b_.y, c_.y));
  const double divisior = 2.0;

  return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divisior, (min_y + max_y) / divisior}};
}

parshina::point_t parshina::Triangle::getCenter() const
{
  const double vertex_count = 3.0;
  return {(a_.x + b_.x + c_.x) / vertex_count, (a_.y + b_.y + c_.y) / vertex_count};
}

void parshina::Triangle::move(const point_t & pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void parshina::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void parshina::Triangle::scale(double coef)
{
  if (coef <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  const point_t center = getCenter();
  a_.x = center.x + (a_.x - center.x) * coef;
  a_.y = center.y + (a_.y - center.y) * coef;
  b_.x = center.x + (b_.x - center.x) * coef;
  b_.y = center.y + (b_.y - center.y) * coef;
  c_.x = center.x + (c_.x - center.x) * coef;
  c_.y = center.y + (c_.y - center.y) * coef;
}
