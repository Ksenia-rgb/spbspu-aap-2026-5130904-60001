#include <polygon.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <new>
#include <stdexcept>

#include <base-types.hpp>
#include <clone-shape.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>

degtyarev::Polygon::Polygon(const Polygon& other):
  points_(nullptr),
  count_(other.count_)
{
  points_ = static_cast< point_t* >(malloc(count_ * sizeof(point_t)));
  if (points_ == nullptr)
  {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i] = other.points_[i];
  }
}

degtyarev::Polygon::Polygon(const point_t* points, size_t count):
  points_(nullptr),
  count_(count)
{
  const size_t min_count = 3;
  if (points == nullptr || count_ < min_count)
  {
    throw std::invalid_argument("invalid polygon");
  }
  if (count_ > std::numeric_limits< size_t >::max() / sizeof(point_t))
  {
    throw std::bad_alloc();
  }
  points_ = static_cast< point_t* >(malloc(count_ * sizeof(point_t)));
  if (points_ == nullptr)
  {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i] = points[i];
  }
  if (getArea() == 0)
  {
    free(points_);
    throw std::invalid_argument("area = 0");
  }
}

namespace
{
  degtyarev::point_t offset(degtyarev::point_t point, degtyarev::point_t origin) noexcept
  {
    return {point.x - origin.x, point.y - origin.y};
  }

  double cross(degtyarev::point_t lhs, degtyarev::point_t rhs) noexcept
  {
    return lhs.x * rhs.y - rhs.x * lhs.y;
  }
}

double degtyarev::Polygon::getArea() const noexcept
{
  double sum = 0.0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    sum += cross(offset(points_[i], points_[0]), offset(points_[j], points_[0]));
  }
  const double area = std::abs(sum) / 2;
  return area;
}

degtyarev::Polygon::~Polygon() noexcept
{
  free(points_);
}

degtyarev::point_t degtyarev::Polygon::getCenter() const noexcept
{
  double twice_area = 0.0;
  double sum_x = 0.0;
  double sum_y = 0.0;
  for (size_t i = 0; i < count_; ++i)
  {
    const size_t j = (i + 1) % count_;
    const point_t lhs = offset(points_[i], points_[0]);
    const point_t rhs = offset(points_[j], points_[0]);
    const double c = cross(lhs, rhs);
    twice_area += c;
    sum_x += (lhs.x + rhs.x) * c;
    sum_y += (lhs.y + rhs.y) * c;
  }
  const double divider = 3 * twice_area;
  return {points_[0].x + sum_x / divider, points_[0].y + sum_y / divider};
}

degtyarev::rectangle_t degtyarev::Polygon::getFrameRect() const noexcept
{
  double minx = points_[0].x;
  double maxx = points_[0].x;
  double miny = points_[0].y;
  double maxy = points_[0].y;
  for (size_t i = 1; i < count_; ++i)
  {
    minx = std::min(minx, points_[i].x);
    maxx = std::max(maxx, points_[i].x);
    miny = std::min(miny, points_[i].y);
    maxy = std::max(maxy, points_[i].y);
  }

  return makeFrame({minx, miny}, {maxx, maxy});
}

void degtyarev::Polygon::move(double dx, double dy) noexcept
{
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i].x += dx;
    points_[i].y += dy;
  }
}

void degtyarev::Polygon::move(point_t pos) noexcept
{
  const point_t center = getCenter();
  const double dx = pos.x - center.x;
  const double dy = pos.y - center.y;
  move(dx, dy);
}

void degtyarev::Polygon::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("k <= 0");
  }
  const point_t center = getCenter();
  for (size_t i = 0; i < count_; ++i)
  {
    points_[i].x = center.x + (points_[i].x - center.x) * k;
    points_[i].y = center.y + (points_[i].y - center.y) * k;
  }
}

degtyarev::Shape* degtyarev::Polygon::clone() const
{
  return detail::cloneShape(*this);
}
