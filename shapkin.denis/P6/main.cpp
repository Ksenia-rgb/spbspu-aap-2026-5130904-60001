#include <cstddef>
#include <exception>
#include <iostream>
#include <utility>
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

namespace shapkin {
  void printComposite(const CompositeShape & composite)
  {
    for (size_t i = 0; i < composite.size(); ++i) {
      printShape(composite.at(i), i + 1);
    }
    std::cout << "Total area = " << composite.getArea() << '\n';
    std::cout << "Common frame: ";
    printFrame(composite.getFrameRect());
  }
}

int main()
{
  shapkin::point_t point{0.0, 0.0};
  double factor = 0.0;

  std::cout << "Enter point (x y) and scale factor: ";
  if (!(std::cin >> point.x >> point.y >> factor)) {
    std::cerr << "Input error: numbers expected\n";
    return 1;
  }
  if (factor <= 0.0) {
    std::cerr << "Input error: factor must be positive\n";
    return 1;
  }

  try {
    const double width = 6.0;
    const double height = 4.0;
    const double radius_x = 5.0;
    const double radius_y = 3.0;
    const shapkin::Rectangle rectangle(width, height, {1.0, 2.0});
    const shapkin::Ellipse ellipse({10.0, 5.0}, radius_x, radius_y);

    shapkin::CompositeShape composite;
    composite.append(rectangle);
    composite.append(ellipse);

    std::cout << "\nBefore scaling:\n";
    shapkin::printComposite(composite);
    shapkin::scaleAbout(composite, point, factor);
    std::cout << "After scaling:\n";
    shapkin::printComposite(composite);

    shapkin::CompositeShape copy(composite);
    const shapkin::CompositeShape moved(std::move(copy));
    std::cout << "Shapes in copy: " << moved.size() << '\n';
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
