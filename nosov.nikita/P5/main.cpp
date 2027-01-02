#include <iostream>
#include <cstddef>
#include <exception>
#include <cmath>
#include "rectangle.hpp"
#include "ellipse.hpp"
#include "shape-utils.hpp"

namespace nosov
{
  void printShapes(const Shape* const* shapes, std::size_t count);
}

void nosov::printShapes(const Shape* const* shapes, std::size_t count)
{
  double sum = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    std::cout << area << '\n';
    sum += area;

    const rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  std::cout << sum << '\n';

  const rectangle_t frame = getFrameRect(shapes, count);
  std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
}

int main()
{
  const std::size_t count = 3;
  nosov::Shape** shapes = nullptr;
  int result = 0;
  try
  {
    const double r1_width = 4.0;
    const double r1_height = 6.0;

    const double e1_x = 2.0;
    const double e1_y = 3.0;
    const double e1_a = 2.0;
    const double e1_b = 3.0;

    const double r2_x = 5.0;
    const double r2_y = 5.0;
    const double r2_width = 2.0;
    const double r2_height = 4.0;

    shapes = new nosov::Shape*[count]();
    shapes[0] = new nosov::Rectangle({0.0, 0.0}, r1_width, r1_height);
    shapes[1] = new nosov::Ellipse({e1_x, e1_y}, e1_a, e1_b);
    shapes[count - 1] = new nosov::Rectangle({r2_x, r2_y}, r2_width, r2_height);

    nosov::printShapes(shapes, count);

    double x = 0;
    double y = 0;
    double k = 0;

    std::cin >> x >> y >> k;
    if (!std::cin || k <= 0 || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k))
    {
      std::cerr << "Bad Input" << '\n';
      result = 1;
    }
    else
    {
      const nosov::point_t pos{x, y};
      nosov::scaleShapes(shapes, count, pos, k);
      nosov::printShapes(shapes, count);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    const int shape_error = 2;
    result = shape_error;
  }
  if (shapes != nullptr)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
  delete[] shapes;
  return result;
}
