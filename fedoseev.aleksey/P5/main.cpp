#include <cstddef>
#include <algorithm>
#include <exception>
#include <iostream>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "rubber.hpp"
namespace
{
  double getTotalArea(const fedoseev::Shape* const* shapes, size_t count)
  {
    double totalArea = 0;
    for (size_t i = 0; i < count; ++i)
    {
      totalArea += shapes[i]->getArea();
    }
    return totalArea;
  }
  fedoseev::rectangle_t getTotalFrameRect(const fedoseev::Shape* const* shapes, size_t count)
  {
    const fedoseev::rectangle_t first = shapes[0]->getFrameRect();

    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (size_t i = 1; i < count; ++i)
    {
      const fedoseev::rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    const fedoseev::point_t center = {(left + right) / 2, (bottom + top) / 2};
    return {right - left, top - bottom, center};
  }

  void printFrame(std::ostream& out, const fedoseev::rectangle_t& frame)
  {
    out << "width " << frame.width << ", height " << frame.height;
    out << ", center (" << frame.pos.x << ", " << frame.pos.y << ")" << "\n";
  }

  void printInfo(std::ostream& out, const fedoseev::Shape* const* shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      out << "Shape " << (i + 1) << ": area " << shapes[i]->getArea() << "\n";
      out << "  frame: ";
      printFrame(out, shapes[i]->getFrameRect());
    }
    out << "Total area: " << getTotalArea(shapes, count) << "\n";
    out << "Total frame: ";
    printFrame(out, getTotalFrameRect(shapes, count));
  }

  void izotropicScale(fedoseev::Shape* const* shapes, size_t count,
      const fedoseev::point_t& center, double factor)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const fedoseev::point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const fedoseev::point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);

      shapes[i]->move((before.x - after.x) * factor, (before.y - after.y) * factor);
    }
  }
}
int main()
{
  int exitResult = 0;

  const size_t shapesCount = 3;

  fedoseev::Shape* shapes[shapesCount] = {nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new fedoseev::Rectangle({0.0, 0.0}, 4.0, 5.0);
    shapes[1] = new fedoseev::Xquare({1.0, 1.0}, 3.0);
    shapes[2] = new fedoseev::Rubber({-1.0, -1.0}, 1.0, {0.0, 0.0}, 3.0);

    std::cout << "Before scale:\n";
    printInfo(std::cout, shapes, shapesCount);

    fedoseev::point_t center = {0.0, 0.0};
    double factor = 0;
    std::cin >> center.x >> center.y >> factor;
    if (!std::cin || !(factor > 0.0))
    {
      std::cerr << "Invalid scale parameters\n";
      exitResult = 1;
    }
    else
    {
      izotropicScale(shapes, shapesCount, center, factor);
      std::cout << "After scale:\n";
      printInfo(std::cout, shapes, shapesCount);
    }
  } catch (...)
  {
    exitResult = 2;
  }

  for (size_t i = 0; i < shapesCount; ++i)
  {
    delete shapes[i];
  }
  return exitResult;
}
