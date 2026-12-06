#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  void checkPoint(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Invalid triangle coordinates");
    }
  }

  void checkFactor(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling factor");
    }
  }

  double crossProduct(point_t a, point_t b, point_t c)
  {
    return (b.x - a.x) * (c.y - a.y)
      - (b.y - a.y) * (c.x - a.x);
  }
}

Triangle::Triangle(point_t a, point_t b, point_t c) :
  a_(a),
  b_(b),
  c_(c)
{
  checkPoint(a_);
  checkPoint(b_);
  checkPoint(c_);

  if (crossProduct(a_, b_, c_) == 0.0)
  {
    throw std::invalid_argument("Triangle points must not be collinear");
  }

  center_.x = (a_.x + b_.x + c_.x) / 3.0;
  center_.y = (a_.y + b_.y + c_.y) / 3.0;
}

double Triangle::getArea() const
{
  return std::abs(crossProduct(a_, b_, c_)) / 2.0;
}

rectangle_t Triangle::getFrameRect() const
{
  double minX = std::min(a_.x, std::min(b_.x, c_.x));
  double maxX = std::max(a_.x, std::max(b_.x, c_.x));

  double minY = std::min(a_.y, std::min(b_.y, c_.y));
  double maxY = std::max(a_.y, std::max(b_.y, c_.y));

  rectangle_t frame;

  frame.width = maxX - minX;
  frame.height = maxY - minY;

  frame.pos.x = (minX + maxX) / 2.0;
  frame.pos.y = (minY + maxY) / 2.0;

  return frame;
}

void Triangle::move(point_t pos)
{
  checkPoint(pos);

  double dx = pos.x - center_.x;
  double dy = pos.y - center_.y;

  move(dx, dy);
}

void Triangle::move(double dx, double dy)
{
  if (!std::isfinite(dx) || !std::isfinite(dy))
  {
    throw std::invalid_argument("Invalid displacement");
  }

  a_.x += dx;
  a_.y += dy;

  b_.x += dx;
  b_.y += dy;

  c_.x += dx;
  c_.y += dy;

  center_.x += dx;
  center_.y += dy;
}

void Triangle::scale(double factor)
{
  checkFactor(factor);

  a_.x = center_.x + (a_.x - center_.x) * factor;
  a_.y = center_.y + (a_.y - center_.y) * factor;

  b_.x = center_.x + (b_.x - center_.x) * factor;
  b_.y = center_.y + (b_.y - center_.y) * factor;

  c_.x = center_.x + (c_.x - center_.x) * factor;
  c_.y = center_.y + (c_.y - center_.y) * factor;
}
