#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

erin::Triangle::Triangle(const point_t &a, const point_t &b, const point_t &c):
  vertices_{a, b, c}
{
  if (!(getArea() > 0.0))
  {
    throw std::invalid_argument("Invalid triangle vertices");
  }
}

erin::Shape *erin::Triangle::clone() const
{
  return new Triangle(*this);
}

double erin::Triangle::getArea() const
{
  const point_t &a = vertices_[0];
  const point_t &b = vertices_[1];
  const point_t &c = vertices_[2];
  constexpr double half = 0.5;
  return half * std::fabs((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y));
}

erin::point_t erin::Triangle::center() const
{
  constexpr double count = 3.0;
  const double x = (vertices_[0].x + vertices_[1].x + vertices_[2].x) / count;
  const double y = (vertices_[0].y + vertices_[1].y + vertices_[2].y) / count;
  return {x, y};
}

erin::rectangle_t erin::Triangle::getFrameRect() const
{
  double left = vertices_[0].x;
  double right = left;
  double bottom = vertices_[0].y;
  double top = bottom;
  for (const point_t &p : vertices_)
  {
    left = std::min(left, p.x);
    right = std::max(right, p.x);
    bottom = std::min(bottom, p.y);
    top = std::max(top, p.y);
  }
  constexpr double half = 0.5;
  return {right - left, top - bottom, {(left + right) * half, (top + bottom) * half}};
}

void erin::Triangle::move(const point_t &pos)
{
  const point_t mid = center();
  move(pos.x - mid.x, pos.y - mid.y);
}

void erin::Triangle::move(double dx, double dy)
{
  for (point_t &p : vertices_)
  {
    p.x += dx;
    p.y += dy;
  }
}

void erin::Triangle::scale(double k)
{
  if (!(k > 0.0))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  const point_t mid = center();
  for (point_t &p : vertices_)
  {
    p.x = mid.x + (p.x - mid.x) * k;
    p.y = mid.y + (p.y - mid.y) * k;
  }
}
