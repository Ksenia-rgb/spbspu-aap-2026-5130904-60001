#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
  void checkPoint(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Invalid Complexquad coordinates");
    }
  }

  void checkFactor(double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling factor");
    }
  }

  double crossProduct(point_t a, point_t b)
  {
    return a.x * b.y - a.y * b.x;
  }

  double crossProduct(point_t a, point_t b, point_t c)
  {
    point_t ab = {b.x - a.x, b.y - a.y};
    point_t ac = {c.x - a.x, c.y - a.y};

    return crossProduct(ab, ac);
  }

  point_t findIntersection(point_t a, point_t b,
                           point_t c, point_t d)
  {
    point_t ab = {b.x - a.x, b.y - a.y};
    point_t cd = {d.x - c.x, d.y - c.y};

    double denominator = crossProduct(ab, cd);

    if (denominator == 0.0)
    {
      throw std::invalid_argument("Complexquad edges must intersect properly");
    }

    point_t ac = {c.x - a.x, c.y - a.y};

    double t = crossProduct(ac, cd) / denominator;
    double u = crossProduct(ac, ab) / denominator;

    if (t <= 0.0 || t >= 1.0 || u <= 0.0 || u >= 1.0)
    {
      throw std::invalid_argument("Complexquad must have an internal intersection");
    }

    point_t intersection;

    intersection.x = a.x + t * ab.x;
    intersection.y = a.y + t * ab.y;

    return intersection;
  }
}

Complexquad::Complexquad(point_t a, point_t b,
                         point_t c, point_t d) :
  a_(a),
  b_(b),
  c_(c),
  d_(d)
{
  checkPoint(a_);
  checkPoint(b_);
  checkPoint(c_);
  checkPoint(d_);

  center_ = findIntersection(a_, b_, c_, d_);
}

double Complexquad::getArea() const
{
  double first = std::abs(crossProduct(center_, b_, c_)) / 2.0;
  double second = std::abs(crossProduct(center_, d_, a_)) / 2.0;

  return first + second;
}

rectangle_t Complexquad::getFrameRect() const
{
  double minX = std::min(std::min(a_.x, b_.x),
                         std::min(c_.x, d_.x));
  double maxX = std::max(std::max(a_.x, b_.x),
                         std::max(c_.x, d_.x));

  double minY = std::min(std::min(a_.y, b_.y),
                         std::min(c_.y, d_.y));
  double maxY = std::max(std::max(a_.y, b_.y),
                         std::max(c_.y, d_.y));

  rectangle_t frame;

  frame.width = maxX - minX;
  frame.height = maxY - minY;

  frame.pos.x = (minX + maxX) / 2.0;
  frame.pos.y = (minY + maxY) / 2.0;

  return frame;
}

void Complexquad::move(point_t pos)
{
  checkPoint(pos);

  double dx = pos.x - center_.x;
  double dy = pos.y - center_.y;

  move(dx, dy);
}

void Complexquad::move(double dx, double dy)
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

  d_.x += dx;
  d_.y += dy;

  center_.x += dx;
  center_.y += dy;
}

void Complexquad::scale(double factor)
{
  checkFactor(factor);

  a_.x = center_.x + (a_.x - center_.x) * factor;
  a_.y = center_.y + (a_.y - center_.y) * factor;

  b_.x = center_.x + (b_.x - center_.x) * factor;
  b_.y = center_.y + (b_.y - center_.y) * factor;

  c_.x = center_.x + (c_.x - center_.x) * factor;
  c_.y = center_.y + (c_.y - center_.y) * factor;

  d_.x = center_.x + (d_.x - center_.x) * factor;
  d_.y = center_.y + (d_.y - center_.y) * factor;
}
