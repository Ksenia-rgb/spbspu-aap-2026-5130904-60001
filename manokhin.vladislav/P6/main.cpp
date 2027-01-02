#include <iostream>

#include "../common/composite-figure.hpp"
#include "../common/shape_func.hpp"

namespace manokhin
{
  constexpr size_t COMPOSITE_FIGURE_SIZE = 3;
  constexpr size_t POINTS_SIZE = 5;
  constexpr size_t WIDTH = 5;
  constexpr size_t HEIGHT = 2;
  constexpr size_t SEVEN = 7;
  constexpr size_t SIX = 6;
  constexpr size_t FIVE = 5;
}

int main()
{
  manokhin::CompositeFigure figure;
  manokhin::point_t points[manokhin::POINTS_SIZE]
      = {{1, 1}, {2, 2}, {3, manokhin::FIVE}, {manokhin::SIX, manokhin::SEVEN}, {0, -1}};
  manokhin::Shape *rect = nullptr;
  manokhin::Shape *polygon = nullptr;
  manokhin::Shape *regular = nullptr;

  try
  {
    rect = new manokhin::Rectangle(manokhin::WIDTH, manokhin::HEIGHT, {1, 1});
    figure.append(rect);
    rect = nullptr;

    polygon = new manokhin::Polygon(points, manokhin::POINTS_SIZE);
    figure.preappend(polygon);
    polygon = nullptr;

    regular = new manokhin::Regular({-1, -2}, manokhin::SIX, 2);
    figure.add(regular, 1);
    regular = nullptr;
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Bad alloc";
    delete rect;
    delete polygon;
    delete regular;
    return 1;
  }

  manokhin::print(std::cout, figure);
  std::cout << '\n';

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

  try
  {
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
