#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <diamond.hpp>
#include <rectangle.hpp>
#include <scale-demo.hpp>
#include <shape.hpp>

namespace sudakov
{
  constexpr size_t shape_count = 2;
}

int main()
{
  sudakov::Shape** const shapes
      = reinterpret_cast< sudakov::Shape** >(std::malloc(sudakov::shape_count * sizeof(sudakov::Shape*)));
  if (shapes == nullptr)
  {
    std::cerr << "Not enough memory\n";
    return 1;
  }

  try
  {
    sudakov::Rectangle rectangle(sudakov::rectangle_width, sudakov::rectangle_height, {0.0, 0.0});
    sudakov::Diamond diamond(sudakov::diamond_horizontal, sudakov::diamond_vertical, sudakov::diamond_pos);
    shapes[0] = std::addressof(rectangle);
    shapes[1] = std::addressof(diamond);

    sudakov::runScaleDemo(std::cin, std::cout, shapes, sudakov::shape_count);
  }
  catch (const std::invalid_argument& error)
  {
    std::free(shapes);
    std::cerr << error.what() << '\n';
    return 1;
  }

  std::free(shapes);
  return 0;
}
