#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include "base-types.hpp"
#include "diamond.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace sudakov
{
  constexpr size_t shape_count = 2;
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double diamond_horizontal = 6.0;
  constexpr double diamond_vertical = 4.0;
  constexpr point_t diamond_pos = {2.0, 1.0};

  std::ostream& printShapes(std::ostream& output, const Shape* const* shapes, const size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("No shapes");
    }

    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    double total_area = 0.0;

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
      total_area += area;

      output << area << ' ' << frame.width << ' ' << frame.height << ' ';
      output << frame.pos.x << ' ' << frame.pos.y << '\n';

      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }

    const double width = right - left;
    const double height = top - bottom;
    const point_t center = {left + width / 2, bottom + height / 2};
    output << "Total area: " << total_area << '\n';
    output << "Frame: " << width << ' ' << height << ' ';
    return output << center.x << ' ' << center.y;
  }

  void scaleShapes(Shape* const* shapes, const size_t count, const point_t pos, const double factor)
  {
    if (!std::isfinite(factor) or factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }

    for (size_t i = 0; i < count; ++i)
    {
      const point_t old_pos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(pos);
      const point_t new_pos = shapes[i]->getFrameRect().pos;
      const double dx = (old_pos.x - new_pos.x) * factor;
      const double dy = (old_pos.y - new_pos.y) * factor;
      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }
}

int main()
{
  sudakov::Shape** const shapes
      = reinterpret_cast< sudakov::Shape** >(std::malloc(sudakov::shape_count * sizeof(sudakov::Shape*)));
  if (shapes == nullptr)
  {
    std::cerr << "Not enough memory\n";
    return 1;
  }

  try
  {
    sudakov::Rectangle rectangle(sudakov::rectangle_width, sudakov::rectangle_height, {0.0, 0.0});
    sudakov::Diamond diamond(sudakov::diamond_horizontal, sudakov::diamond_vertical, sudakov::diamond_pos);
    shapes[0] = std::addressof(rectangle);
    shapes[1] = std::addressof(diamond);

    std::cout << "Before\n";
    sudakov::printShapes(std::cout, shapes, sudakov::shape_count) << '\n';

    sudakov::point_t pos = {0.0, 0.0};
    double factor = 0.0;
    std::cin >> pos.x >> pos.y >> factor;
    if (!std::cin or !std::isfinite(pos.x) or !std::isfinite(pos.y) or !std::isfinite(factor) or factor <= 0.0)
    {
      std::free(shapes);
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    sudakov::scaleShapes(shapes, sudakov::shape_count, pos, factor);
    std::cout << "After\n";
    sudakov::printShapes(std::cout, shapes, sudakov::shape_count) << '\n';
  }
  catch (const std::invalid_argument& error)
  {
    std::free(shapes);
    std::cerr << error.what() << '\n';
    return 1;
  }

  std::free(shapes);
  return 0;
}
