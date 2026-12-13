#include <iostream>
#include <stdexcept>
#include "../common/shape-utils.hpp"
#include "../common/rectangle.hpp"
#include "../common/concave.hpp"
#include "../common/triangle.hpp"

int main()
{
  constexpr int five = 5;
  const size_t n = 3;
  tretyakov::Shape **const shapes = reinterpret_cast< tretyakov::Shape ** >(malloc(n * sizeof(tretyakov::Shape *)));
  if (!shapes)
  {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }
  for (size_t i = 0; i < n; ++i)
  {
    shapes[i] = nullptr;
  }
  try
  {
    shapes[0] = new tretyakov::Triangle({0, 0}, {4, 0}, {0, 3});
    shapes[1] = new tretyakov::Concave({0, 0}, {4, 0}, {2, 1}, {2, 4});
    shapes[2] = new tretyakov::Rectangle({4, 2, {five, five}});
    std::cout << "Initial shapes\n";
    tretyakov::printShapes(shapes, n);
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cout << "Enter center(x, y) and scale coef: \n";
    if (!(std::cin >> x >> y >> k))
    {
      throw std::invalid_argument("Wrong value");
    }
    tretyakov::scaleAll(shapes, n, {x, y}, k);
    std::cout << "After scailing: \n";
    tretyakov::printShapes(shapes, n);
    const double total_area = tretyakov::getTotalArea(shapes, n);
    std::cout << "Total area of shapes: " << total_area << "\n";
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    tretyakov::deleteShapes(shapes, n);
    return 1;
  }
  tretyakov::deleteShapes(shapes, n);
  return 0;
}
