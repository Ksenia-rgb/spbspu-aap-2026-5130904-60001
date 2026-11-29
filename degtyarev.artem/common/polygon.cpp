#include "polygon.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <new>
#include <stdexcept>

namespace degtyarev
{
  Polygon::Polygon(const Polygon& other):
    points_(nullptr),
    count_(other.count_)
  {
    points_ = reinterpret_cast< point_t* >(malloc(count_ * sizeof(point_t)));
    if (points_ == nullptr)
    {
      throw std::bad_alloc();
    }
    for (size_t i = 0; i < count_; ++i)
    {
      points_[i] = other.points_[i];
    }
  }

  Polygon::Polygon(const point_t* points, size_t count):
    points_(nullptr),
    count_(count)
  {
    if (count_ < 3)
    {
      throw std::invalid_argument("count < 3");
    }
    points_ = reinterpret_cast< point_t* >(malloc(count_ * sizeof(point_t)));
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

  double Polygon::getArea() const
  {
    double sum = 0.0;
    for (size_t i = 0; i < count_; ++i)
    {
      const size_t j = (i + 1) % count_;
      sum += points_[i].x * points_[j].y - points_[j].x * points_[i].y;
    }
    return std::abs(sum) / 2;
  }

  Polygon::~Polygon()
  {
    free(points_);
  }

  point_t Polygon::getCenter() const
  {
    double twice_area = 0.0;
    double sum_x = 0.0;
    double sum_y = 0.0;
    for (size_t i = 0; i < count_; ++i)
    {
      const size_t j = (i + 1) % count_;
      const double c = points_[i].x * points_[j].y - points_[j].x * points_[i].y;
      twice_area += c;
      sum_x += (points_[i].x + points_[j].x) * c;
      sum_y += (points_[i].y + points_[j].y) * c;
    }
    const double divider = 3 * twice_area;
    return {sum_x / divider, sum_y / divider};
  }

  rectangle_t Polygon::getFrameRect() const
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

    rectangle_t rec = {};
    rec.height = maxy - miny;
    rec.width = maxx - minx;
    rec.pos = {minx + rec.width / 2, miny + rec.height / 2};
    return rec;
  }

  void Polygon::move(double dx, double dy)
  {
    for (size_t i = 0; i < count_; ++i)
    {
      points_[i].x += dx;
      points_[i].y += dy;
    }
  }

  void Polygon::move(point_t pos)
  {
    const point_t center = getCenter();
    const double dx = pos.x - center.x;
    const double dy = pos.y - center.y;
    move(dx, dy);
  }

  void Polygon::scale(double k)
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

  Shape* Polygon::clone() const
  {
    return new Polygon(*this);
  }
}
