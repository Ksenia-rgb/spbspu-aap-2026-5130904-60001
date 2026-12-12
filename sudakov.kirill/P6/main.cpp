#include <exception>
#include <iostream>
#include <diamond.hpp>
#include <rectangle.hpp>
#include <scale-demo.hpp>
#include "composite-shape.hpp"

int main()
{
  try
  {
    sudakov::CompositeShape shapes;
    shapes.append(sudakov::Rectangle(sudakov::rectangle_width, sudakov::rectangle_height, {0.0, 0.0}));
    shapes.append(sudakov::Diamond(sudakov::diamond_horizontal, sudakov::diamond_vertical, sudakov::diamond_pos));
    sudakov::runScaleDemo(std::cin, std::cout, shapes.data(), shapes.size());
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
