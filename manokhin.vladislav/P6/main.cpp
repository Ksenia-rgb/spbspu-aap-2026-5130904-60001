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
  manokhin::point_t points[manokhin::POINTS_SIZE] = {{1, 1}, {2, 2}, {3, 5}, {6, 7}, {0, -1}};
  manokhin::Shape * rect = nullptr;
  manokhin::Shape * polygon = nullptr;
  manokhin::Shape * regular = nullptr;

  try {
    rect = new manokhin::Rectangle(manokhin::WIDTH, manokhin::HEIGHT, {1, 1});
    figure.append(rect);
    rect = nullptr;

    polygon = new manokhin::Polygon(points, manokhin::POINTS_SIZE);
    figure.preappend(polygon);
    polygon = nullptr;

    regular = new manokhin::Regular({-1, -2}, 6, 2);
    figure.add(regular, 1);
    regular = nullptr;
  } catch (const std::bad_alloc &) {
    std::cerr << "Bad alloc";
    delete rect;
    delete polygon;
    delete regular;
    return 1;
  }

  manokhin::print(std::cout, figure);

  double x = 0.0, y = 0.0, k = 0.0;
  if (!(std::cin >> x >> y >> k))
  {
    std::cerr << "Bad input";
    delete rect;
    delete polygon;
    delete regular;
    return 1;
  }

  const manokhin::point_t p = {x, y};

  try {
    manokhin::isotropScale(figure, p, k);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what();
    delete rect;
    delete polygon;
    delete regular;
    return 1;
  }

  manokhin::print(std::cout, figure);

  delete rect;
  delete polygon;
  delete regular;

  return 0;
}