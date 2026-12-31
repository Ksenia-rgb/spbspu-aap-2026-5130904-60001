#include "shape-utils.hpp"
#include <algorithm>
#include <iostream>

void shapkin::scaleAbout(Shape & shape, const point_t & point, double factor) noexcept
{
  const point_t center = shape.getFrameRect().pos;
  shape.move(point);
  shape.scale(factor);
  shape.move((center.x - point.x) * factor, (center.y - point.y) * factor);
}

shapkin::rectangle_t shapkin::getCommonFrame(const Shape * const * shapes, size_t count) noexcept
{
  if (count == 0) {
    return {0.0, 0.0, {0.0, 0.0}};
  }

  rectangle_t frame = shapes[0]->getFrameRect();
  double left = frame.pos.x - frame.width / 2;
  double right = frame.pos.x + frame.width / 2;
  double bottom = frame.pos.y - frame.height / 2;
  double top = frame.pos.y + frame.height / 2;

  for (size_t i = 1; i < count; ++i) {
    frame = shapes[i]->getFrameRect();
    left = std::min(left, frame.pos.x - frame.width / 2);
    right = std::max(right, frame.pos.x + frame.width / 2);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2);
    top = std::max(top, frame.pos.y + frame.height / 2);
  }

  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void shapkin::printFrame(const rectangle_t & frame)
{
  std::cout << "width = " << frame.width << ", height = " << frame.height;
  std::cout << ", center = (" << frame.pos.x << "; " << frame.pos.y << ")\n";
}

void shapkin::printShape(const Shape & shape, size_t number)
{
  std::cout << "Shape " << number << ": area = " << shape.getArea() << ", frame: ";
  printFrame(shape.getFrameRect());
}
