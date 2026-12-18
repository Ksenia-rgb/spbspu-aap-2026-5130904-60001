#include "triangle.hpp"
#include <algorithm>
#include <stdexcept>
#include <cmath>

namespace tretyakov
{
  constexpr double two = 2;
  constexpr double three = 3;
  Triangle::Triangle(point_t a, point_t b, point_t c):
    a_(a),
    b_(b),
    c_(c)
  {}

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) / three, (a_.y + b_.y + c_.y) / three};
  }

  double Triangle::getArea() const
  {
    const double cross = (b_.x - a_.x) * (c_.y - a_.y) - (b_.y - a_.y) * (c_.x - a_.x);
    return std::abs(cross) / two;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double min_x = std::min({a_.x, b_.x, c_.x});
    const double max_x = std::max({a_.x, b_.x, c_.x});
    const double min_y = std::min({a_.y, b_.y, c_.y});
    const double max_y = std::max({a_.y, b_.y, c_.y});
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

  void Triangle::move(point_t new_pos)
  {
    const point_t center = getCenter();
    move(new_pos.x - center.x, new_pos.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    b_.x += dx;
    c_.x += dx;
    a_.y += dy;
    b_.y += dy;
    c_.y += dy;
  }

  void Triangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::logic_error("Coef must be positive");
    }
    const point_t center = getCenter();
    a_.x = center.x + (a_.x - center.x) * k;
    a_.y = center.y + (a_.y - center.y) * k;
    b_.x = center.x + (b_.x - center.x) * k;
    b_.y = center.y + (b_.y - center.y) * k;
    c_.x = center.x + (c_.x - center.x) * k;
    c_.y = center.y + (c_.y - center.y) * k;
  }

  Shape* Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
