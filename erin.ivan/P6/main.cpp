#include <algorithm>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <rectangle.hpp>
#include <square.hpp>
#include <triangle.hpp>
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

  void printRect(std::ostream &out, const rectangle_t &r)
  {
    out << "w=" << r.width << " h=" << r.height;
    out << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
  }

  void printAll(std::ostream &out, const CompositeShape &shapes)
  {
    double sum = 0.0;
    rectangle_t frame{};
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.get(i);
      const rectangle_t r = shape.getFrameRect();
      frame = i == 0 ? r : frameUnion(frame, r);
      sum += shape.getArea();
      out << "Shape " << i + 1 << ": area=" << shape.getArea() << ", frame: ";
      printRect(out, r);
    }
    out << "Total area: " << sum << "\nTotal frame: ";
    printRect(out, frame);
  }

  void scaleAll(CompositeShape &shapes, const point_t &pt, double k)
  {
    if (!(k > 0.0))
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.get(i);
      const point_t before = shape.getFrameRect().pos;
      shape.move(pt);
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
    constexpr erin::rectangle_t first = {4.0, 6.0, {1.0, 2.0}};
    constexpr double side = 5.0;
    constexpr erin::point_t squarePos = {-3.0, 1.0};
    erin::CompositeShape shapes;
    shapes.append(erin::Rectangle(first.pos, first.width, first.height));
    shapes.append(erin::Square(squarePos, side));
    constexpr erin::point_t b = {4.0, 0.0};
    constexpr erin::point_t c = {0.0, 3.0};
    shapes.append(erin::Triangle({0.0, 0.0}, b, c));
    std::cout << std::fixed << std::setprecision(2) << "Before:\n";
    erin::printAll(std::cout, shapes);
    erin::point_t point{};
    double k = 0.0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      throw std::invalid_argument("Invalid input");
    }
    erin::scaleAll(shapes, point, k);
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
