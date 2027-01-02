#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"

namespace parshina
{
  void printFrameRect(const rectangle_t& frame);
  rectangle_t getTotalFrameRect(const CompositeShape& shapes);
  void printShapes(const CompositeShape& shapes);
  void scaleShapes(CompositeShape& shapes, const point_t& point, double coef);
}

void parshina::printFrameRect(const rectangle_t& frame)
{
  std::cout << "width: " << frame.width;
  std::cout << ", height: " << frame.height;
  std::cout << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

parshina::rectangle_t parshina::getTotalFrameRect(const CompositeShape& shapes)
{
  const double divisor = 2.0;
  const rectangle_t first = shapes.first().getFrameRect();

  double left = first.pos.x - first.width / divisor;
  double right = first.pos.x + first.width / divisor;
  double bottom = first.pos.y - first.height / divisor;
  double top = first.pos.y + first.height / divisor;

  for (size_t i = 1; i < shapes.size(); ++i)
  {
    const rectangle_t frame = shapes.at(i).getFrameRect();

    left = std::min(left, frame.pos.x - frame.width / divisor);
    right = std::max(right, frame.pos.x + frame.width / divisor);
    bottom = std::min(bottom, frame.pos.y - frame.height / divisor);
    top = std::max(top, frame.pos.y + frame.height / divisor);
  }

  return {right - left, top - bottom, {(left + right) / divisor, (bottom + top) / divisor}};
}

void parshina::printShapes(const CompositeShape& shapes)
{
  double total_area = 0.0;

  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape& shape = shapes.at(i);
    const double area = shape.getArea();

    std::cout << "Shape " << i + 1 << ", area: " << area << '\n';
    printFrameRect(shape.getFrameRect());

    total_area += area;
  }

  std::cout << "Total area: " << total_area << '\n';

  if (!shapes.empty())
  {
    std::cout << "Total frame: ";
    printFrameRect(getTotalFrameRect(shapes));
  }
}

void parshina::scaleShapes(CompositeShape& shapes, const point_t& point, double coef)
{
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    Shape& shape = shapes.at(i);

    const rectangle_t before = shape.getFrameRect();
    shape.scale(coef);
    const rectangle_t after = shape.getFrameRect();

    const double center_x = point.x + (before.pos.x - point.x) * coef;
    const double center_y = point.y + (before.pos.y - point.y) * coef;

    shape.move(center_x - after.pos.x, center_y - after.pos.y);
  }
}

int main()
{
  try
  {
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const double rectangle_center_y = 2.0;
    const double xquare_center_x = -2.0;
    const double xquare_diagonal = 4.0;
    const double triangle_vertex_x = 4.0;
    const double triangle_vertex_y = 3.0;

    const parshina::Rectangle rectangle({rectangle_width, rectangle_height, {1.0, rectangle_center_y}});
    const parshina::Xquare xquare({xquare_center_x, 1.0}, xquare_diagonal);
    const parshina::Triangle triangle({0.0, 0.0}, {triangle_vertex_x, 0.0}, {1.0, triangle_vertex_y});

    parshina::CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(xquare);
    shapes.append(triangle);

    std::cout << "Before scaling:\n";
    parshina::printShapes(shapes);

    parshina::point_t point = {};
    double coef = 0.0;

    std::cout << "Enter x, y and scale coefficient:\n";
    if (!std::cout)
    {
      std::cerr << "Output error\n";
      return 2;
    }

    if (!(std::cin >> point.x >> point.y >> coef) || coef <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    parshina::scaleShapes(shapes, point, coef);

    std::cout << "After scaling:\n";
    parshina::printShapes(shapes);

    if (!std::cout)
    {
      std::cerr << "Output error\n";
      return 2;
    }
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }

  return 0;
}

