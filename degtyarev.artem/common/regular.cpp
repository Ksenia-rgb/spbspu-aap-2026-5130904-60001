#include "regular.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace degtyarev
{
  const double pi = std::acos(-1.0);

  Regular::Regular(point_t center, point_t vertex, size_t count):
    center_(center),
    radius_(std::hypot(vertex.x - center.x, vertex.y - center.y)),
    angle_(std::atan2(vertex.y - center.y, vertex.x - center.x)),
    count_(count)
  {
    if ((radius_ <= 0) || (count_ < 3))
    {
      throw std::invalid_argument("vertex == center or count < 3");
    }
  }

  double Regular::getArea() const
  {
    return count_ * radius_ * radius_ * std::sin((2 * pi) / count_) / 2;
  }

  rectangle_t Regular::getFrameRect() const
  {
    double minx = center_.x + radius_ * std::cos(angle_);
    double maxx = minx;
    double miny = center_.y + radius_ * std::sin(angle_);
    double maxy = miny;
    for (size_t i = 1; i < count_; ++i)
    {
      const double alpha = angle_ + 2 * pi * i / count_;
      const double x = center_.x + radius_ * std::cos(alpha);
      const double y = center_.y + radius_ * std::sin(alpha);
      minx = std::min(minx, x);
      maxx = std::max(maxx, x);
      miny = std::min(miny, y);
      maxy = std::max(maxy, y);
    }

    rectangle_t rec = {};
    rec.height = maxy - miny;
    rec.width = maxx - minx;
    rec.pos = {minx + rec.width / 2, miny + rec.height / 2};
    return rec;
  }

  void Regular::move(point_t pos)
  {
    center_ = pos;
  }

  void Regular::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Regular::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k <= 0");
    }

    radius_ *= k;
  }

  Shape* Regular::clone() const
  {
    return new Regular(*this);
  }
}
