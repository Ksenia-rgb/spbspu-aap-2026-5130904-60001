#include <iostream>

#include "geo_figures.hpp"
#include "math_oper.hpp"
#include "shape.hpp"

namespace manokhin
{
  constexpr size_t SIZE = 3;
  constexpr double RECT_WIDTH = 10.0;
  constexpr double RECT_HEIGHT = 20.0;
  constexpr size_t POLY_SIZE = 5;
  constexpr size_t REGULAR_N = 6;
  constexpr double REGULAR_SIDE = 2.0;

  void deleteShapes(Shape *arr[], size_t const size)
  {
    for (size_t i = 0; i < size; i++)
    {
      delete arr[i];
    }
    delete[] arr;
  }

  void isotropScale(Shape *arr[], size_t const size, point_t const p, double const k)
  {
    for (size_t i = 0; i < size; i++)
    {
      arr[i]->move(-p.x, -p.y);
      arr[i]->scale(k);
      arr[i]->move(p.x, p.y);
    }
  }

  std::ostream &print(std::ostream &out, Shape *arr[], size_t const size)
  {
    out << "Areas:";
    for (size_t i = 0; i < size; i++)
    {
      out << ' ' << arr[i]->getArea();
    }

    out << '\n' << "Sum of areas: ";
    double sm = 0;
    for (size_t i = 0; i < size; i++)
    {
      sm += arr[i]->getArea();
    }

    double left_x = arr[0]->getFrameRect().pos.x;
    double right_x = arr[0]->getFrameRect().pos.x;
    double top_y = arr[0]->getFrameRect().pos.y;
    double bottom_y = arr[0]->getFrameRect().pos.y;

    out << sm << '\n' << "FrameRect of each:";
    for (size_t i = 0; i < size; i++)
    {
      const rectangle_t rect = arr[i]->getFrameRect();

      left_x = min(left_x, rect.pos.x);
      right_x = max(right_x, rect.pos.x);
      top_y = max(top_y, rect.pos.y);
      bottom_y = min(bottom_y, rect.pos.y);

      out << " w: " << rect.width << " h: " << rect.height << " pos: " << rect.pos.x << " " << rect.pos.y << '\n';
    }

    out << '\n' << "FrameRect shared:";
    const point_t pos = {(right_x + left_x) / 2, (top_y + bottom_y) / 2};
    const rectangle_t rect{right_x - left_x, top_y - bottom_y, pos};
    out << " w: " << rect.width << " h: " << rect.height << " pos: " << rect.pos.x << " " << rect.pos.y;

    return out;
  }
}

int main()
{
  manokhin::Shape **const arr = new manokhin::Shape *[manokhin::SIZE];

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
    manokhin::isotropScale(arr, manokhin::SIZE, p, k);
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
