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

    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {left + width / 2, bottom + height / 2}};
  }
}
