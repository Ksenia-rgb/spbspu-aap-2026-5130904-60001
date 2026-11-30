#include "shape.hpp"
#include <cstddef>

namespace parshina
{
  void clearShapes(Shape ** shapes, size_t count);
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

int main()
{
  return 0;
}
