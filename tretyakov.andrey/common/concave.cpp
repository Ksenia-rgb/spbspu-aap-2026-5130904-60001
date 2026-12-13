#include "concave.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace tretyakov
{
  constexpr double two = 2;
  Concave::Concave(point_t a, point_t b, point_t c, point_t d):
    a_(a),
    b_(b),
    c_(c),
    d_(d)
  {}

  double Concave::getArea() const
  {
    const double term1 = a_.x * b_.y - b_.x * a_.y;
    const double term2 = b_.x * c_.y - c_.x * b_.y;
    const double term3 = c_.x * d_.y - d_.x * c_.y;
    const double term4 = d_.x * a_.y - a_.x * d_.y;
    return std::abs(term1 + term2 + term3 + term4) / two;
  }

  rectangle_t Concave::getFrameRect() const
  {
    const double min_x = std::min({a_.x, b_.x, c_.x, d_.x});
    const double max_x = std::max({a_.x, b_.x, c_.x, d_.x});
    const double min_y = std::min({a_.y, b_.y, c_.y, d_.y});
    const double max_y = std::max({a_.y, b_.y, c_.y, d_.y});
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
  }

  point_t Concave::getCenter() const
  {
    return c_;
  }

  void Concave::move(point_t new_pos)
  {
    move(new_pos.x - c_.x, new_pos.y - c_.y);
  }

  void Concave::move(double dx, double dy)
  {
    a_.x += dx;
    b_.x += dx;
    c_.x += dx;
    d_.x += dx;
    a_.y += dy;
    b_.y += dy;
    c_.y += dy;
    d_.y += dy;
  }

  void Concave::scale(double k)
  {
    if (k <= 0)
    {
      throw std::logic_error("Scale must be positive");
    }
    a_.x = c_.x + (a_.x - c_.x) * k;
    a_.y = c_.y + (a_.y - c_.y) * k;
    b_.x = c_.x + (b_.x - c_.x) * k;
    b_.y = c_.y + (b_.y - c_.y) * k;
    d_.x = c_.x + (d_.x - c_.x) * k;
    d_.y = c_.y + (d_.y - c_.y) * k;
  }

  Shape* Concave::clone() const
  {
    return new Concave(*this);
  }
}
