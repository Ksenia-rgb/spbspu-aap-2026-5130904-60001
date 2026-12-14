#include <iostream>
#include <stdexcept>
#include <rectangle.hpp>
#include "composite-shape.hpp"

int main()
{
  try
  {
    const kotyurgina::point_t pos = {0.0, 0.0};
    const double width = 4.0;
    const double height = 6.0;
    const kotyurgina::Rectangle rectangle(pos, width, height);

    kotyurgina::CompositeShape shapes;
    shapes.append(rectangle);
    std::cout << shapes.size() << '\n';
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    const int internal_error = 2;
    return internal_error;
  }
  return 0;
}
