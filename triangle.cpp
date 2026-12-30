#include "triangle.hpp"
#include <stdexcept>
#include <algorithm>
#include <cmath>

namespace efremenko
{
  Triangle::Triangle(const point_t &p1, const point_t &p2, const point_t &p3)
    : p1_(p1), p2_(p2), p3_(p3)
  {
    center_.x = (p1.x + p2.x + p3.x) / 3.0;
    center_.y = (p1.y + p2.y + p3.y) / 3.0;
  }

  double Triangle::getArea() const
  {
    const double dx1 = p2_.x - p1_.x;
    const double dy1 = p2_.y - p1_.y;
    const double dx2 = p3_.x - p1_.x;
    const double dy2 = p3_.y - p1_.y;
    return std::abs(dx1 * dy2 - dx2 * dy1) / 2.0;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double min_x = std::min({p1_.x, p2_.x, p3_.x});
    const double max_x = std::max({p1_.x, p2_.x, p3_.x});
    const double min_y = std::min({p1_.y, p2_.y, p3_.y});
    const double max_y = std::max({p1_.y, p2_.y, p3_.y});

    rectangle_t frame = {};
    frame.width = max_x - min_x;
    frame.height = max_y - min_y;
    frame.pos.x = min_x + frame.width / 2.0;
    frame.pos.y = min_y + frame.height / 2.0;
    return frame;
  }

  void Triangle::move(double dx, double dy)
  {
    p1_.x += dx;
    p1_.y += dy;
    p2_.x += dx;
    p2_.y += dy;
    p3_.x += dx;
    p3_.y += dy;
    center_.x += dx;
    center_.y += dy;
  }

  void Triangle::move(const point_t &pos)
  {
    const double dx = pos.x - center_.x;
    const double dy = pos.y - center_.y;
    move(dx, dy);
  }

  void Triangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    p1_.x = center_.x + (p1_.x - center_.x) * coefficient;
    p1_.y = center_.y + (p1_.y - center_.y) * coefficient;
    p2_.x = center_.x + (p2_.x - center_.x) * coefficient;
    p2_.y = center_.y + (p2_.y - center_.y) * coefficient;
    p3_.x = center_.x + (p3_.x - center_.x) * coefficient;
    p3_.y = center_.y + (p3_.y - center_.y) * coefficient;
  }
}
