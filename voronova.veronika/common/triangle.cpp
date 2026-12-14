#include "triangle.hpp"

#include <cmath>
#include <algorithm>

voronova::Triangle::Triangle(const point_t &a, const point_t &b, const point_t &c):
  a_(a),
  b_(b),
  c_(c)
{}

double voronova::Triangle::getArea() const
{
  return std::abs((b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y)) / 2;
}

voronova::rectangle_t voronova::Triangle::getFrameRect() const
{
  const double minX = std::min(a_.x, std::min(b_.x, c_.x));
  const double maxX = std::max(a_.x, std::max(b_.x, c_.x));
  const double minY = std::min(a_.y, std::min(b_.y, c_.y));
  const double maxY = std::max(a_.y, std::max(b_.y, c_.y));
  const double width = maxX - minX;
  const double height = maxY - minY;
  const point_t pos = {(minX + maxX) / 2, (minY + maxY) / 2};
  const rectangle_t rect = {width, height, pos};
  return rect;
}

void voronova::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  b_.x += dx;
  c_.x += dx;

  a_.y += dy;
  b_.y += dy;
  c_.y += dy;
}

void voronova::Triangle::move(const point_t &point)
{
  const double centerX = (a_.x + b_.x + c_.x) / 3;
  const double centerY = (a_.y + b_.y + c_.y) / 3;
  const double moveLenX = point.x - centerX;
  const double moveLenY = point.y - centerY;
  move(moveLenX, moveLenY);
}

void voronova::Triangle::scale(double k)
{
  const double centerX = (a_.x + b_.x + c_.x) / 3;
  const double centerY = (a_.y + b_.y + c_.y) / 3;

  a_.x = centerX + (a_.x - centerX) * k;
  b_.x = centerX + (b_.x - centerX) * k;
  c_.x = centerX + (c_.x - centerX) * k;

  a_.y = centerY + (a_.y - centerY) * k;
  b_.y = centerY + (b_.y - centerY) * k;
  c_.y = centerY + (c_.y - centerY) * k;
}
voronova::Shape* voronova::Triangle::clone() const
{
  return new voronova::Triangle(*this);
}
