#include "rectangle.hpp"
#include "diamond.hpp"
#include <cstddef>
#include <iostream>
#include "base-types.hpp"
#include "shape.hpp"

int main()
{
  const sudakov::Rectangle rectangle(4.0, 2.0, {0.0, 0.0});
  const sudakov::Diamond diamond(6.0, 4.0, {2.0, 1.0});
  constexpr size_t count = 2;
  const sudakov::Shape* const shapes[count] = {&rectangle, &diamond};

  for (size_t i = 0; i < count; ++i) {
    const sudakov::rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << shapes[i]->getArea() << '\n';
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  return 0;
}
