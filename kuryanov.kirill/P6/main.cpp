#include <algorithm>
#include <exception>
#include <iostream>
#include <stddef.h>
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace kuryanov
{
  static std::ostream& printFrame(std::ostream& out, const rectangle_t& frame)
  {
    return out << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y;
  }

  static void printShapes(const CompositeShape& shapes)
  {
    constexpr double half = 0.5;
    const rectangle_t first = shapes.first().getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    double total_area = 0.0;

    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.get(i);
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();
      total_area += area;
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
      printFrame(std::cout << area << ' ', frame) << '\n';
    }

    const double width = right - left;
    const double height = top - bottom;
    printFrame(std::cout << total_area << '\n', {width, height, {left + width * half, bottom + height * half}}) << '\n';
  }

  static void scaleShapes(CompositeShape& shapes, point_t center, double ratio)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      Shape& shape = shapes.get(i);
      const point_t before = shape.getFrameRect().pos;
      shape.scale(ratio);
      const point_t after = shape.getFrameRect().pos;
      const double dx = (before.x - after.x) + (ratio - 1.0) * (before.x - center.x);
      const double dy = (before.y - after.y) + (ratio - 1.0) * (before.y - center.y);
      shape.move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr kuryanov::point_t origin{0.0, 0.0};
    constexpr kuryanov::point_t circle_center{5.0, 0.0};
    constexpr kuryanov::point_t bubble_center{6.0, 0.0};
    constexpr double bubble_radius = 2.0;
    constexpr kuryanov::point_t a{0.0, 3.0};
    constexpr kuryanov::point_t b{4.0, 3.0};
    constexpr kuryanov::point_t concave_center{1.0, 4.0};
    constexpr kuryanov::point_t d{0.0, 7.0};

    kuryanov::CompositeShape shapes;
    shapes.append(kuryanov::Rectangle(rectangle_width, rectangle_height, origin));
    shapes.append(kuryanov::Bubble(circle_center, bubble_radius, bubble_center));
    shapes.append(kuryanov::Concave(a, b, concave_center, d));
    kuryanov::printShapes(shapes);

    kuryanov::point_t scale_center{};
    double ratio = 0.0;
    if (!(std::cin >> scale_center.x >> scale_center.y >> ratio) || !(ratio > 0.0))
    {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    kuryanov::scaleShapes(shapes, scale_center, ratio);
    kuryanov::printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    constexpr int internal_error = 2;
    std::cerr << error.what() << '\n';
    return internal_error;
  }
}
