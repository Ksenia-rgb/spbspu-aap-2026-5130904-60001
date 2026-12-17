#include <iostream>

#include "../common/geo_figures.hpp"
#include "../common/shape_func.hpp"
#include "../common/shape.hpp"

namespace manokhin
{
  constexpr size_t COMPOSITE_FIGURE_SIZE = 3;
  constexpr double RECT_WIDTH = 10.0;
  constexpr double RECT_HEIGHT = 20.0;
  constexpr size_t POLY_SIZE = 5;
  constexpr size_t REGULAR_N = 6;
  constexpr double REGULAR_SIDE = 2.0;

}

int main()
{
  manokhin::Shape **const arr = new manokhin::Shape *[manokhin::COMPOSITE_FIGURE_SIZE];

  size_t j = 0;
  try
  {
    arr[j++] = new manokhin::Rectangle(manokhin::RECT_WIDTH, manokhin::RECT_HEIGHT, {1, 1});
    manokhin::point_t points[] = {{0, 1}, {3, 3}, {manokhin::POLY_SIZE, 2}, {2, 2}, {1, 0}};
    arr[j++] = new manokhin::Polygon(points, manokhin::POLY_SIZE);
    arr[j++] = new manokhin::Regular({-1, -2}, manokhin::REGULAR_N, manokhin::REGULAR_SIDE);
  }
  catch (std::bad_alloc const &e)
  {
    std::cerr << "Bad alloc";
    manokhin::deleteShapes(arr, j);
    return 1;
  }

  manokhin::print(std::cout, arr, j);

  double x = 0.0, y = 0.0, k = 0.0;
  if (!(std::cin >> x >> y >> k))
  {
    std::cerr << "Bad input";
    manokhin::deleteShapes(arr, j);
    return 1;
  }
  if (k <= 0)
  {
    std::cerr << "Coef can't be negative";
    manokhin::deleteShapes(arr, j);
    return 1;
  }
  const manokhin::point_t p = {x, y};

  try
  {
    manokhin::isotropScale(arr, manokhin::COMPOSITE_FIGURE_SIZE, p, k);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what();
    manokhin::deleteShapes(arr, j);
    return 1;
  }
  catch (...)
  {
    std::cerr << "Error";
    manokhin::deleteShapes(arr, j);
    return 1;
  }

  manokhin::print(std::cout, arr, j);
  manokhin::deleteShapes(arr, j);
  return 0;
}
