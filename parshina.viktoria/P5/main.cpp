#include "shape.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>

namespace parshina
{
  void clearShapes(Shape ** shapes, size_t count);
  rectangle_t getTotalFrameRect(Shape * const * shapes, size_t count);
  void printFrameRect(const rectangle_t & frame);
}

void parshina::clearShapes(Shape ** shapes, size_t count)
{
  if (shapes != nullptr)
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }

  delete[] shapes;
}

void parshina::printFrameRect(const rectangle_t & frame)
{
  std::cout << "width: " << frame.width << ", height: " << frame.height
      << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

parshina::rectangle_t parshina::getTotalFrameRect(Shape * const * shapes, size_t count)
{
  const rectangle_t first = shapes[0]->getFrameRect();

  double left = first.pos.x - first.width / 2.0;
  double right = first.pos.x + first.width / 2.0;
  double bottom = first.pos.y - first.height / 2.0;
  double top = first.pos.y + first.height / 2.0;

  for (size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    left = std::min(left, frame.pos.x - frame.width / 2.0);
    right = std::max(right, frame.pos.x + frame.width / 2.0);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2.0);
    top = std::max(top, frame.pos.y + frame.height / 2.0);
  }

  return {
    right - left,
    top - bottom,
    {(left + right) / 2.0, (bottom + top) / 2.0}
  };
}

int main()
{
  return 0;
}
