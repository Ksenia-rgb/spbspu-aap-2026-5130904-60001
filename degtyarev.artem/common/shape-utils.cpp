#include <shape-utils.hpp>

#include <algorithm>
#include <cstddef>
#include <ostream>
#include <stdexcept>

#include <base-types.hpp>
#include <shape.hpp>

std::ostream& degtyarev::printFrame(std::ostream& out, const rectangle_t& rect)
{
  return out << rect.width << ' ' << rect.height << ' ' << rect.pos.x << ' ' << rect.pos.y;
}

std::ostream& degtyarev::printShape(std::ostream& out, const Shape& shape)
{
  out << shape.getArea() << ' ';
  return printFrame(out, shape.getFrameRect());
}

void degtyarev::scaleFromPoint(Shape& shape, point_t point, double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("k <= 0");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move({0.0, 0.0});
  const point_t after = shape.getFrameRect().pos;
  const point_t center = {before.x - after.x, before.y - after.y};
  shape.scale(k);
  shape.move({center.x + (k - 1) * (center.x - point.x), center.y + (k - 1) * (center.y - point.y)});
}

degtyarev::rectangle_t degtyarev::makeFrame(point_t left_bottom, point_t right_top) noexcept
{
  const double width = right_top.x - left_bottom.x;
  const double height = right_top.y - left_bottom.y;
  const double x = left_bottom.x + width / 2;
  const double y = left_bottom.y + height / 2;
  return {width, height, {x, y}};
}

degtyarev::rectangle_t degtyarev::unite(const rectangle_t& lhs, const rectangle_t& rhs) noexcept
{
  const double lhs_left = lhs.pos.x - lhs.width / 2;
  const double lhs_right = lhs.pos.x + lhs.width / 2;
  const double lhs_bottom = lhs.pos.y - lhs.height / 2;
  const double lhs_top = lhs.pos.y + lhs.height / 2;

  const double rhs_left = rhs.pos.x - rhs.width / 2;
  const double rhs_right = rhs.pos.x + rhs.width / 2;
  const double rhs_bottom = rhs.pos.y - rhs.height / 2;
  const double rhs_top = rhs.pos.y + rhs.height / 2;

  const double left = std::min(lhs_left, rhs_left);
  const double right = std::max(lhs_right, rhs_right);
  const double bottom = std::min(lhs_bottom, rhs_bottom);
  const double top = std::max(lhs_top, rhs_top);

  return makeFrame({left, bottom}, {right, top});
}

double degtyarev::getTotalArea(const Shape* const* arr, size_t size)
{
  double sum = 0.0;
  for (size_t i = 0; i < size; ++i)
  {
    sum += arr[i]->getArea();
  }
  return sum;
}

degtyarev::rectangle_t degtyarev::getOverallFrame(const Shape* const* arr, size_t size)
{
  if (size == 0)
  {
    throw std::invalid_argument("empty array");
  }
  rectangle_t rec = arr[0]->getFrameRect();
  for (size_t i = 1; i < size; ++i)
  {
    rec = unite(rec, arr[i]->getFrameRect());
  }
  return rec;
}

void degtyarev::scaleAll(Shape* const* arr, size_t size, point_t point, double k)
{
  for (size_t i = 0; i < size; ++i)
  {
    scaleFromPoint(*arr[i], point, k);
  }
}
