#include <iostream>
#include <exception>
#include <cmath>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "composite-shape.hpp"
#include "composite-shape-utils.hpp"

int main()
{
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

    const nosov::Rectangle r1({0.0, 0.0}, r1_width, r1_height);
    const nosov::Ellipse e1({e1_x, e1_y}, e1_a, e1_b);
    const nosov::Rectangle r2({r2_x, r2_y}, r2_width, r2_height);

    nosov::CompositeShape shapes;
    shapes.append(r1);
    shapes.append(e1);
    shapes.append(r2);

    nosov::printShapes(shapes);

    double x = 0;
    double y = 0;
    double k = 0;

    std::cin >> x >> y >> k;
    if (!std::cin || k <= 0 || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(k))
    {
      std::cerr << "Bad Input" << '\n';
      return 1;
    }

    const nosov::point_t pos{x, y};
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
