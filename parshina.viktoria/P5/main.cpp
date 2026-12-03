#include <algorithm>
#include <cstddef>
#include <iostream>
#include <exception>
#include <stdexcept>

#include "rectangle.hpp"
#include "triangle.hpp"
#include "xquare.hpp"

namespace parshina
{
  void clearShapes(Shape **shapes, size_t count);
  rectangle_t getTotalFrameRect(Shape *const *shapes, size_t count);
  void printFrameRect(const rectangle_t &frame);
  void printShapes(Shape *const *shapes, size_t count);
  void scaleShapes(Shape **shapes, size_t count, const point_t &point, double coef);
}

void parshina::clearShapes(Shape **shapes, size_t count)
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

void parshina::printFrameRect(const rectangle_t &frame)
{
  std::cout << "width: " << frame.width;
  std::cout << ", height: " << frame.height;
  std::cout << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

parshina::rectangle_t parshina::getTotalFrameRect(Shape *const *shapes, size_t count)
{
  const double divisior = 2.0;
  const rectangle_t first = shapes[0]->getFrameRect();

  double left = first.pos.x - first.width / divisior;
  double right = first.pos.x + first.width / divisior;
  double bottom = first.pos.y - first.height / divisior;
  double top = first.pos.y + first.height / divisior;

  for (size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    left = std::min(left, frame.pos.x - frame.width / divisior);
    right = std::max(right, frame.pos.x + frame.width / divisior);
    bottom = std::min(bottom, frame.pos.y - frame.height / divisior);
    top = std::max(top, frame.pos.y + frame.height / divisior);
  }

  return {right - left, top - bottom, {(left + right) / divisior, (bottom + top) / divisior}};
}

void parshina::printShapes(Shape *const *shapes, size_t count)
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

void parshina::scaleShapes(Shape **shapes, size_t count, const point_t &point, double coef)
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
  const size_t count = 3;
  const double rectangle_width = 4.0;
  const double rectangle_height = 2.0;
  const double rectangle_center_y = 2.0;
  const double xquare_center_x = -2.0;
  const double xquare_diagonal = 4.0;
  const double triangle_vertex_x = 4.0;
  const double triangle_vertex_y = 3.0;
  parshina::Shape **shapes = nullptr;

  try
  {
    shapes = new parshina::Shape *[count]();
    shapes[0] = new parshina::Rectangle({rectangle_width, rectangle_height, {1.0, rectangle_center_y}});
    shapes[1] = new parshina::Xquare({xquare_center_x, 1.0}, xquare_diagonal);
    shapes[2] = new parshina::Triangle({0.0, 0.0}, {triangle_vertex_x, 0.0}, {1.0, triangle_vertex_y});

    std::cout << "Before scaling:\n";
    parshina::printShapes(shapes, count);

    parshina::point_t point = {};
    double coef = 0.0;
    std::cout << "Enter x, y and scale coefficient:\n";

    if (!std::cout)
    {
      std::cerr << "Output error\n";
      parshina::clearShapes(shapes, count);
      return 2;
    }

    if (!(std::cin >> point.x >> point.y >> coef) || coef <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    parshina::scaleShapes(shapes, count, point, coef);
    std::cout << "After scaling:\n";
    parshina::printShapes(shapes, count);

    if (!std::cout)
    {
      std::cerr << "Output error\n";
      parshina::clearShapes(shapes, count);
      return 2;
    }
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << e.what() << '\n';
    parshina::clearShapes(shapes, count);
    return 1;
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    parshina::clearShapes(shapes, count);
    return 2;
  }

  parshina::clearShapes(shapes, count);
  return 0;
}
