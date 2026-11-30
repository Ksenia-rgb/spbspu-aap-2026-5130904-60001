#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "circle.hpp"
#include "rectangle.hpp"
#include "rubber.hpp"
#include "shape.hpp"

namespace zhdaneev
{
  rectangle_t getTotalFrameRect(const Shape * const * shapes, size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2.0;
    double right = first.pos.x + first.width / 2.0;
    double bottom = first.pos.y - first.height / 2.0;
    double top = first.pos.y + first.height / 2.0;
    for (size_t i = 1; i < count; ++i)
    {
      rectangle_t frame = shapes[i]->getFrameRect();
      const double l = frame.pos.x - frame.width / 2.0;
      const double r = frame.pos.x + frame.width / 2.0;
      const double b = frame.pos.y - frame.height / 2.0;
      const double t = frame.pos.y + frame.height / 2.0;
      left = l < left ? l : left;
      right = r > right ? r : right;
      bottom = b < bottom ? b : bottom;
      top = t > top ? t : top;
    }
    return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
  }

  void printFrame(std::ostream & out, const rectangle_t & frame)
  {
    out << "width = " << frame.width << ", height = " << frame.height;
    out << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")";
  }

  void printShapes(std::ostream & out, const char * const * names,
    const Shape * const * shapes, size_t count)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      out << names[i] << ": area = " << area << ", frame: ";
      printFrame(out, shapes[i]->getFrameRect());
      out << "\n";
      totalArea += area;
    }
    out << "Total area: " << totalArea << "\n";
    out << "Total frame: ";
    printFrame(out, getTotalFrameRect(shapes, count));
    out << "\n";
  }
  void scaleAboutPoint(Shape * const * shapes, size_t count, const point_t & p, double factor)
  {
    if (!(factor > 0.0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    for (size_t i = 0; i < count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      shapes[i]->move(factor * (before.x - after.x), factor * (before.y - after.y));
    }
  }
}

int main()
{
  using zhdaneev::Circle;
  using zhdaneev::point_t;
  using zhdaneev::Rectangle;
  using zhdaneev::Rubber;
  using zhdaneev::Shape;

  const size_t count = 3;
  const char * const names[] = {"Rectangle", "Circle", "Rubber"};

  Shape ** shapes = new Shape *[count]();
  int status = 0;
  try
  {
    shapes[0] = new Rectangle({0.0, 0.0}, 4.0, 2.0);
    shapes[1] = new Circle({5.0, 5.0}, 1.5);
    shapes[2] = new Rubber({-3.0, -2.0}, 1.0, {-2.5, -1.5}, 3.0);

    point_t scalePoint = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling point (x y) and scaling factor: ";
    if (!(std::cin >> scalePoint.x >> scalePoint.y >> factor))
    {
      throw std::invalid_argument("invalid input");
    }

    std::cout << "Before scaling:\n";
    zhdaneev::printShapes(std::cout, names, shapes, count);
    zhdaneev::scaleAboutPoint(shapes, count, scalePoint, factor);
    std::cout << "After scaling:\n";
    zhdaneev::printShapes(std::cout, names, shapes, count);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    status = 1;
  }

  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  delete[] shapes;
  return status;
}
