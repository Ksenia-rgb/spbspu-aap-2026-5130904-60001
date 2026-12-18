#include "shape-utils.hpp"

#include <algorithm>
#include <iostream>

fedoseev::rectangle_t fedoseev::uniteFrames(const rectangle_t& first, const rectangle_t& second)
{
  const double left = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
  const double right = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
  const double bottom = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
  const double top = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void fedoseev::printFrame(std::ostream& out, const rectangle_t& frame)
{
  out << "width " << frame.width << ", height " << frame.height;
  out << ", center (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void fedoseev::scaleAt(Shape& shape, const point_t& point, double factor)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - after.x) * factor, (before.y - after.y) * factor);
}
