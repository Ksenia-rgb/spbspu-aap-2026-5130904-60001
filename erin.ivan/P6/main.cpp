#include <algorithm>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace erin
{
  rectangle_t frameUnion(const rectangle_t &a, const rectangle_t &b)
  {
    constexpr double half = 0.5;
    const double left = std::min(a.pos.x - half * a.width, b.pos.x - half * b.width);
    const double right = std::max(a.pos.x + half * a.width, b.pos.x + half * b.width);
    const double bottom = std::min(a.pos.y - half * a.height, b.pos.y - half * b.height);
    const double top = std::max(a.pos.y + half * a.height, b.pos.y + half * b.height);
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  void printRect(std::ostream &out, const rectangle_t &box)
  {
    out << "w=" << box.width << " h=" << box.height;
    out << " pos=(" << box.pos.x << ", " << box.pos.y << ")\n";
  }

  void printAll(std::ostream &out, const CompositeShape &shapes)
  {
    double sum = 0.0;
    rectangle_t frame{};
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.get(i);
      const rectangle_t box = shape.getFrameRect();
      frame = i == 0 ? box : frameUnion(frame, box);
      sum += shape.getArea();
      out << "Shape " << i + 1 << ": area=" << shape.getArea() << ", frame: ";
      printRect(out, box);
    }
    out << "Total area: " << sum << "\nTotal frame: ";
    printRect(out, frame);
  }

  void scaleAll(CompositeShape &shapes, const point_t &pivot, double k)
  {
    if (!(k > 0.0))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.get(i);
      const point_t before = shape.getFrameRect().pos;
      shape.move(pivot);
      const point_t after = shape.getFrameRect().pos;
      shape.scale(k);
      shape.move((before.x - after.x) * k, (before.y - after.y) * k);
    }
  }
}

int main()
{
  try
  {
    constexpr erin::rectangle_t rect = {4.0, 6.0, {1.0, 2.0}};
    constexpr double side = 5.0;
    constexpr erin::point_t sqPos = {-3.0, 1.0};
    erin::CompositeShape shapes;
    shapes.append(erin::Rectangle(rect.pos, rect.width, rect.height));
    shapes.append(erin::Square(sqPos, side));
    constexpr erin::point_t b = {4.0, 0.0};
    constexpr erin::point_t c = {0.0, 3.0};
    shapes.append(erin::Triangle({0.0, 0.0}, b, c));
    std::cout << std::fixed << std::setprecision(2) << "Before:\n";
    erin::printAll(std::cout, shapes);
    erin::point_t pivot{};
    double k = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      throw std::invalid_argument("Invalid input");
    }
    erin::scaleAll(shapes, pivot, k);
    std::cout << "After:\n";
    erin::printAll(std::cout, shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
