#include <iostream>
#include "composite-shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/triangle.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"

int main()
{
  try
  {
    tretyakov::Triangle triangle({0, 0}, {4, 0}, {0, 3});
    tretyakov::Concave concave({0, 0}, {4, 0}, {2, 1}, {2, 4});
    tretyakov::Rectangle rectangle({4, 2, {5, 5}});
    tretyakov::CompositeShape composite;
    composite.add(triangle, composite.size()); 
    composite.add(concave, composite.size());
    composite.add(rectangle, composite.size());
    tretyakov::printComposite(composite);
    std::cout << "Enter center(x, y) and coef k: \n";
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cin >> x >> y >> k;
    if (!std::cin || k <= 0) 
    {
      throw std::invalid_argument("Wrong input");
    }
    tretyakov::scaleComposite(composite, {x, y}, k);
    tretyakov::printComposite(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
