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
    std::cout << frame.width << ' ' << frame.height << ' '
        << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  std::cout << sum << '\n';

  const rectangle_t frame = getFrameRect(shapes, count);
  std::cout << frame.width << ' ' << frame.height << ' '
      << frame.pos.x << ' ' << frame.pos.y << '\n';
}

int main()
{
  try
  {
    nosov::Rectangle r1({0.0, 0.0}, 4.0, 6.0);
    nosov::Ellipse e1({2.0, 3.0}, 2.0, 3.0);
    nosov::Rectangle r2({5.0, 5.0}, 2.0, 4.0);

    nosov::Shape* shapes[] = {&r1, &e1, &r2};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    nosov::printShapes(shapes, count);

    double x = 0;
    double y = 0;
    double k = 0;

    std::cin >> x >> y >> k;
    if (!std::cin || k <= 0 || !std::isfinite(x)
        || !std::isfinite(y) || !std::isfinite(k))
    {
      std::cerr << "Bad Input" << '\n';
      return 1;
    }

    const nosov::point_t pos{x, y};
    nosov::scaleShapes(shapes, count, pos, k);

    nosov::printShapes(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 2;
  }
  return 0;
}

