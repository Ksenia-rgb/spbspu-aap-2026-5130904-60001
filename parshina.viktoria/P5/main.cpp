#include "shape.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>

namespace parshina
{
  void clearShapes(Shape ** shapes, size_t count);
  rectangle_t getTotalFrameRect(Shape * const * shapes, size_t count);
  void printFrameRect(const rectangle_t & frame);
  void printShapes(Shape * const * shapes, size_t count);
  void scaleShapes(Shape ** shapes, size_t count, const point_t & point, double coef);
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

void parshina::printShapes(Shape * const * shapes, size_t count)
{
  double total_area = 0.0;

  for (size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    std::cout << "Shape " << i + 1 << ", area: " << area << '\n';
    printFrameRect(shapes[i]->getFrameRect());
    total_area += area;
  }

  std::cout << "Total area: " << total_area << '\n';
  std::cout << "Total frame: ";
  printFrameRect(getTotalFrameRect(shapes, count));
}

void parshina::scaleShapes(Shape ** shapes, size_t count,
    const point_t & point, double coef)
{
  for (size_t i = 0; i < count; ++i)
  {
    const rectangle_t before = shapes[i]->getFrameRect();
    shapes[i]->scale(coef);
    const rectangle_t after = shapes[i]->getFrameRect();

    const double center_x = point.x + (before.pos.x - point.x) * coef;
    const double center_y = point.y + (before.pos.y - point.y) * coef;

    shapes[i]->move(center_x - after.pos.x, center_y - after.pos.y);
  }
}

int main()
{
  return 0;
}
