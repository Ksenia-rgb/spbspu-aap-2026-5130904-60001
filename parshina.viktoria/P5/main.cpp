#include "shape.hpp"
#include <cstddef>
#include <iostream>

namespace parshina
{
  void clearShapes(Shape ** shapes, size_t count);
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

int main()
{
  return 0;
}
