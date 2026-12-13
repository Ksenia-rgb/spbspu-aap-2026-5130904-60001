#include <iostream>

#include "../P5-P6/composite-figure.hpp"
#include "../P5-P6/shape_func.hpp"

namespace manokhin {
  constexpr size_t COMPOSITE_FIGURE_SIZE = 3;
  constexpr size_t POINTS_SIZE = 5;
  constexpr size_t WIDTH = 5;
  constexpr size_t HEIGHT = 2;
}

int main()
{
  manokhin::CompositeFigure figure(manokhin::COMPOSITE_FIGURE_SIZE);
  manokhin::Shape * rect = new manokhin::Rectangle(manokhin::WIDTH, manokhin::HEIGHT, {1, 1});
  manokhin::point_t points[manokhin::POINTS_SIZE] = {{1, 1}, {2, 2}, {3, 5}, {6, 7}, {0, -1}};
  manokhin::Shape * polygon = new manokhin::Polygon(points, manokhin::POINTS_SIZE);
  manokhin::Shape * regular = new manokhin::Regular({-1, -2}, 6, 2);

  try {
    figure.append(rect);
    figure.preappend(polygon);
    figure.add(regular, 1);
  } catch (const std::bad_alloc &) {
    std::cerr << "Bad alloc";
    return 1;
  }
}