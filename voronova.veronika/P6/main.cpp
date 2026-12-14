#include <algorithm>
#include <cstddef>
#include <iostream>

#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace voronova
{
  void printFrame(const rectangle_t& frame)
  {
    std::cout << "width = " << frame.width
              << ", height = " << frame.height
              << ", center = (" << frame.pos.x
              << ", " << frame.pos.y << ")\n";
  }

  rectangle_t getTotalFrame(const CompositeShape& shapes)
  {
    const rectangle_t first_frame = shapes.at(0).getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width / 2;
    double max_x = first_frame.pos.x + first_frame.width / 2;
    double min_y = first_frame.pos.y - first_frame.height / 2;
    double max_y = first_frame.pos.y + first_frame.height / 2;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / 2);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2);
    }

    return {max_x - min_x, max_y - min_y,
      {(min_x + max_x) / 2, (min_y + max_y) / 2}};
  }

  void printShapes(const CompositeShape& shapes)
  {
    double total_area = 0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.at(i);
      const double area = shape.getArea();
      total_area += area;

      std::cout << "shape " << i << ": area = " << area << "; frame: ";
      printFrame(shape.getFrameRect());
    }

    std::cout << "total area = " << total_area << '\n';
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes));
  }

  void scaleShapes(CompositeShape& shapes, const point_t& point, double k)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape& shape = shapes.at(i);
      const point_t old_center = shape.getFrameRect().pos;

      shape.move(point);
      shape.scale(k);
      shape.move((old_center.x - point.x) * k,
                 (old_center.y - point.y) * k);
    }
  }
}

int main()
{
  using namespace voronova;

  CompositeShape shapes;

  const Rectangle rectangle({0, 0}, 4, 3);
  const Triangle triangle({0, 0}, {6, 0}, {0, 3});
  const Diamond diamond({5, 5}, 6, 4);

  shapes.append(rectangle);
  shapes.append(triangle);
  shapes.append(diamond);

  point_t point{};
  double k = 0;

  std::cout << "Enter scaling point x, y and coefficient: ";
  if (!(std::cin >> point.x >> point.y >> k))
  {
    std::cerr << "Input error\n";
    return 1;
  }

  if (k <= 0)
  {
    std::cerr << "Scale error\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(shapes);

  scaleShapes(shapes, point, k);

  std::cout << "After scaling:\n";
  printShapes(shapes);

  return 0;
}
