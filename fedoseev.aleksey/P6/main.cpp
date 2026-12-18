#include <cstddef>
#include <exception>
#include <iostream>

#include "composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/rubber.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"

namespace
{
  void printInfo(std::ostream& out, const fedoseev::CompositeShape& shapes)
  {
    double total_area = 0.0;
    fedoseev::rectangle_t total_frame = shapes.first().getFrameRect();
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const fedoseev::Shape& shape = shapes.get(i);
      const fedoseev::rectangle_t frame = shape.getFrameRect();
      total_area += shape.getArea();
      total_frame = fedoseev::uniteFrames(total_frame, frame);
      out << "Shape " << (i + 1) << ": area " << shape.getArea() << "\n";
      out << "  frame: ";
      fedoseev::printFrame(out, frame);
    }
    out << "Total area: " << total_area << "\n";
    out << "Total frame: ";
    fedoseev::printFrame(out, total_frame);
  }
}

int main()
{
  try
  {
    fedoseev::CompositeShape shapes;

    const double rect_width = 4.0;
    const double rect_height = 5.0;
    const double square_side = 3.0;
    const double inner_radius = 1.0;
    const double outer_radius = 3.0;

    shapes.append(new fedoseev::Rectangle({0.0, 0.0}, rect_width, rect_height));
    shapes.append(new fedoseev::Xquare({1.0, 1.0}, square_side));
    shapes.append(new fedoseev::Rubber({-1.0, -1.0}, inner_radius, {0.0, 0.0}, outer_radius));

    std::cout << "Before scale:\n";
    printInfo(std::cout, shapes);

    fedoseev::point_t center = {0.0, 0.0};
    double factor = 0.0;
    std::cin >> center.x >> center.y >> factor;
    if (!std::cin || !(factor > 0.0))
    {
      std::cerr << "Invalid scale parameters\n";
      return 1;
    }

    for (size_t i = 0; i < shapes.size(); ++i)
    {
      fedoseev::scaleAt(shapes.get(i), center, factor);
    }
    std::cout << "After scale:\n";
    printInfo(std::cout, shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 2;
  }
  return 0;
}
