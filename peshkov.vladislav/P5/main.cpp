#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "rectangle.hpp"
#include "diamond.hpp"
#include "rubber.hpp"

void scaleShapes(Shape* const* shapes, size_t count, const point_t& pos, double factor)
{
  for (size_t i = 0; i < count; ++i) {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->scale(factor);
    const point_t after = shapes[i]->getFrameRect().pos;
    shapes[i]->move(pos.x + (before.x - pos.x) * factor - after.x,
        pos.y + (before.y - pos.y) * factor - after.y);
  }
}

std::ostream& printFrame(std::ostream& out, const rectangle_t& rect)
{
  return out << rect.width << ' ' << rect.height << ' ' << rect.pos.x << ' ' << rect.pos.y;
}

std::ostream& printShapes(std::ostream& out, Shape* const* shapes, size_t count)
{
  const rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - first.width / 2;
  double right = first.pos.x + first.width / 2;
  double bottom = first.pos.y - first.height / 2;
  double top = first.pos.y + first.height / 2;
  double area = 0;
  for (size_t i = 0; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const double current = shapes[i]->getArea();
    area += current;
    out << current << ' ';
    printFrame(out, frame) << '\n';
    left = std::min(left, frame.pos.x - frame.width / 2);
    right = std::max(right, frame.pos.x + frame.width / 2);
    bottom = std::min(bottom, frame.pos.y - frame.height / 2);
    top = std::max(top, frame.pos.y + frame.height / 2);
  }
  out << area << '\n';
  return printFrame(out, {right - left, top - bottom,
      {left + (right - left) / 2.0, bottom + (top - bottom) / 2.0}}) << '\n';
}

int main()
{
  constexpr size_t count = 3;
  Shape** shapes = nullptr;
  try {
    point_t pos{};
    double factor = 0;
    if (!(std::cin >> pos.x >> pos.y >> factor) || !std::isfinite(pos.x) ||
        !std::isfinite(pos.y) || !std::isfinite(factor) || factor <= 0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }
    shapes = new Shape*[count]{};
    shapes[0] = new Rectangle({0.0, 0.0}, 4.0, 2.0);
    shapes[1] = new Diamond({3.0, 2.0}, 4.0, 6.0);
    shapes[2] = new Rubber({5.0, 5.0}, 3.0, {6.0, 5.0}, 1.0);
    printShapes(std::cout, shapes, count);
    scaleShapes(shapes, count, pos, factor);
    printShapes(std::cout, shapes, count);
  } catch (const std::exception& e) {
    if (shapes != nullptr) {
      for (size_t i = 0; i < count; ++i) {
        delete shapes[i];
      }
    }
    delete[] shapes;
    std::cerr << e.what() << '\n';
    return 1;
  }
  for (size_t i = 0; i < count; ++i) {
    delete shapes[i];
  }
  delete[] shapes;
  return 0;
}
