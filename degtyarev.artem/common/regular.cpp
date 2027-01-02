#include <regular.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>

#include <base-types.hpp>
#include <clone-shape.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>

namespace
{
  const double full_angle = 2 * std::acos(-1.0);
}

degtyarev::Regular::Regular(point_t center, point_t vertex, size_t count):
  center_(center),
  radius_(std::hypot(vertex.x - center.x, vertex.y - center.y)),
  angle_(std::atan2(vertex.y - center.y, vertex.x - center.x)),
  count_(count)
{
  const size_t min_count = 3;
  if ((radius_ <= 0) || (count_ < min_count))
  {
    throw std::invalid_argument("vertex == center or count < 3");
  }
}

double degtyarev::Regular::getArea() const noexcept
{
  const double triangle_area = radius_ * radius_ * std::sin(full_angle / count_) / 2;
  return count_ * triangle_area;
}

degtyarev::rectangle_t degtyarev::Regular::getFrameRect() const noexcept
{
  double minx = center_.x + radius_ * std::cos(angle_);
  double maxx = minx;
  double miny = center_.y + radius_ * std::sin(angle_);
  double maxy = miny;
  for (size_t i = 1; i < count_; ++i)
  {
    const double alpha = angle_ + full_angle * i / count_;
    const double x = center_.x + radius_ * std::cos(alpha);
    const double y = center_.y + radius_ * std::sin(alpha);
    minx = std::min(minx, x);
    maxx = std::max(maxx, x);
    miny = std::min(miny, y);
    maxy = std::max(maxy, y);
  }

  return makeFrame({minx, miny}, {maxx, maxy});
}

void degtyarev::Regular::move(point_t pos) noexcept
{
  center_ = pos;
}

void degtyarev::Regular::move(double dx, double dy) noexcept
{
  center_.x += dx;
  center_.y += dy;
}

void degtyarev::Regular::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("k <= 0");
  }

  radius_ *= k;
}

degtyarev::Shape* degtyarev::Regular::clone() const
{
  return detail::cloneShape(*this);
}
