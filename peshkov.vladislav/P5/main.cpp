#include "diamond.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace peshkov {
  void scaleShapes(Shape* const* shapes, size_t count, const point_t& pos, double factor)
  {
    for (size_t i = 0; i < count; ++i) {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      const point_t after = shapes[i]->getFrameRect().pos;
      const double dx = pos.x + (before.x - pos.x) * factor - after.x;
      const double dy = pos.y + (before.y - pos.y) * factor - after.y;
      shapes[i]->move(dx, dy);
    }
  }

  std::ostream& printFrame(std::ostream& out, const rectangle_t& rect)
  {
    return out << rect.width << ' ' << rect.height << ' ' << rect.pos.x << ' ' << rect.pos.y;
  }

  std::ostream& printShapes(std::ostream& out, const Shape* const* shapes, size_t count)
  {
    constexpr double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width * half;
    double right = first.pos.x + first.width * half;
    double bottom = first.pos.y - first.height * half;
    double top = first.pos.y + first.height * half;
    double area = 0;
    for (size_t i = 0; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double current = shapes[i]->getArea();
      area += current;
      out << current << ' ';
      printFrame(out, frame) << '\n';
      left = std::min(left, frame.pos.x - frame.width * half);
      right = std::max(right, frame.pos.x + frame.width * half);
      bottom = std::min(bottom, frame.pos.y - frame.height * half);
      top = std::max(top, frame.pos.y + frame.height * half);
    }
    out << area << '\n';
    const double width = right - left;
    const double height = top - bottom;
    const point_t center{left + width * half, bottom + height * half};
    return printFrame(out, {width, height, center}) << '\n';
  }

  void deleteShapes(Shape** shapes, size_t count)
  {
    if (shapes != nullptr) {
      for (size_t i = 0; i < count; ++i) {
        delete shapes[i];
      }
      delete[] shapes;
    }
  }
}

int main()
{
  constexpr size_t count = 3;
  using shape_ptr_t = peshkov::Shape*;
  shape_ptr_t* shapes = nullptr;
  try {
    shapes = new shape_ptr_t[count]();
    constexpr peshkov::point_t rectangle_center{0.0, 0.0};
    constexpr double rectangle_width = 4.0;
    constexpr double rectangle_height = 2.0;
    constexpr peshkov::point_t diamond_center{3.0, 2.0};
    constexpr double diamond_width = 4.0;
    constexpr double diamond_height = 6.0;
    constexpr peshkov::point_t outer_center{5.0, 5.0};
    constexpr peshkov::point_t inner_center{6.0, 5.0};
    constexpr double outer_radius = 3.0;
    constexpr double inner_radius = 1.0;
    shapes[0] = new peshkov::Rectangle(rectangle_center, rectangle_width, rectangle_height);
    shapes[1] = new peshkov::Diamond(diamond_center, diamond_width, diamond_height);
    shapes[2] = new peshkov::Rubber(outer_center, outer_radius, inner_center, inner_radius);
    peshkov::printShapes(std::cout, shapes, count);
    peshkov::point_t pos{};
    double factor = 0;
    std::cin >> pos.x >> pos.y >> factor;
    const bool valid_pos = std::isfinite(pos.x) && std::isfinite(pos.y);
    if (!std::cin || !valid_pos || !std::isfinite(factor) || factor <= 0) {
      throw std::invalid_argument("Invalid scaling parameters");
    }
    peshkov::scaleShapes(shapes, count, pos, factor);
    peshkov::printShapes(std::cout, shapes, count);
  } catch (const std::exception& e) {
    peshkov::deleteShapes(shapes, count);
    std::cerr << e.what() << '\n';
    return 1;
  }
  peshkov::deleteShapes(shapes, count);
  return 0;
}
