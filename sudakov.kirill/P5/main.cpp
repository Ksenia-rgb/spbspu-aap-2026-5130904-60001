#include "rectangle.hpp"
#include <iostream>
#include "base-types.hpp"
#include "shape.hpp"

int main()
{
  const sudakov::Rectangle rectangle(4.0, 2.0, {0.0, 0.0});
  const sudakov::Shape* const shape = &rectangle;
  const sudakov::rectangle_t frame = shape->getFrameRect();

  std::cout << shape->getArea() << '\n';
  std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';

  return 0;
}
