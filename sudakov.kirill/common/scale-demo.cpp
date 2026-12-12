#include "scale-demo.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <istream>
#include <ostream>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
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

  void runScaleDemo(std::istream& input, std::ostream& output, Shape* const* shapes, const size_t count)
  {
    output << "Before\n";
    printShapes(output, shapes, count) << '\n';

    point_t pos = {0.0, 0.0};
    double factor = 0.0;
    input >> pos.x >> pos.y >> factor;
    if (!input or !std::isfinite(pos.x) or !std::isfinite(pos.y) or !std::isfinite(factor) or factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    scaleShapes(shapes, count, pos, factor);
    output << "After\n";
    printShapes(output, shapes, count) << '\n';
  }
}
