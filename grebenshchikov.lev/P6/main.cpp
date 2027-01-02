#include <iostream>
#include <new>
#include <base-types.hpp>
#include <circle.hpp>
#include <rectangle.hpp>
#include "composite-shape.hpp"

int main()
{
  constexpr grebenshchikov::point_t rectangle_center{1.0, 3.0};
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr grebenshchikov::point_t circle_center{6.0, 3.0};
  constexpr double circle_radius = 1.0;
  const grebenshchikov::Rectangle rect(rectangle_center, rectangle_width, rectangle_height);
  const grebenshchikov::Circle circle(circle_center, circle_radius);
  constexpr int memory_error = 2;

  try
  {
    grebenshchikov::CompositeShape shapes;
    shapes.append(rect);
    shapes.append(circle);
    grebenshchikov::print(std::cout, shapes) << '\n';

    grebenshchikov::point_t pos{};
    double factor = 0.0;
    if (!(std::cin >> pos.x >> pos.y >> factor) || !(factor > 0.0))
    {
      std::cerr << "Expected coordinates and a positive scale factor\n";
      return 1;
    }
    grebenshchikov::scale(shapes, pos, factor);
    grebenshchikov::print(std::cout, shapes) << '\n';
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Not enough memory\n";
    return memory_error;
  }
  return 0;
}
