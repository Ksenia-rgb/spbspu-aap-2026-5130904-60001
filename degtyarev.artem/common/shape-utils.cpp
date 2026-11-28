#include "shape-utils.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace degtyarev
{
  void printFrame(const rectangle_t& rect)
  {
    std::cout << rect.width << ' ' << rect.height << ' ' << rect.pos.x << ' ' << rect.pos.y;
  }

  void scaleFromPoint(Shape& shape, point_t point, double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k <= 0");
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move(point);
    const point_t after = shape.getFrameRect().pos;
    const double dx = after.x - before.x;
    const double dy = after.y - before.y;
    shape.scale(k);
    shape.move(-k * dx, -k * dy);
  }

    rectangle_t unite(const rectangle_t& lhs, const rectangle_t& rhs)
  {
    const double lhsLeft = lhs.pos.x - lhs.width / 2;
    const double lhsRight = lhs.pos.x + lhs.width / 2;
    const double lhsBottom = lhs.pos.y - lhs.height / 2;
    const double lhsTop = lhs.pos.y + lhs.height / 2;

    const double rhsLeft = rhs.pos.x - rhs.width / 2;
    const double rhsRight = rhs.pos.x + rhs.width / 2;
    const double rhsBottom = rhs.pos.y - rhs.height / 2;
    const double rhsTop = rhs.pos.y + rhs.height / 2;

    const double left = std::min(lhsLeft, rhsLeft);
    const double right = std::max(lhsRight, rhsRight);
    const double bottom = std::min(lhsBottom, rhsBottom);
    const double top = std::max(lhsTop, rhsTop);

    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + width / 2, bottom + height / 2}};
  }
}