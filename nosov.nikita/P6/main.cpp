#include <iostream>
#include <exception>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

int main()
{
  try
  {
    const nosov::rectangle_t first{4.0, 6.0, {0.0, 0.0}};
    const nosov::rectangle_t last{2.0, 4.0, {5.0, 5.0}};
    const nosov::point_t center{2.0, 3.0};
    const double radius_x = 2.0;
    const double radius_y = 3.0;

    nosov::CompositeShape shapes;
    shapes.append(nosov::Rectangle(last.pos, last.width, last.height));
    shapes.preappend(nosov::Rectangle(first.pos, first.width, first.height));
    shapes.add(1, nosov::Ellipse(center, radius_x, radius_y));

    nosov::printShapes(shapes);

    nosov::point_t pos{};
    double k = 0.0;
    if (!nosov::readScale(std::cin, pos, k))
    {
      std::cerr << "Bad Input" << '\n';
      return 1;
    }

    nosov::scaleShapes(shapes, pos, k);

    nosov::printShapes(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    const int shape_error = 2;
    return shape_error;
  }
  return 0;
}
