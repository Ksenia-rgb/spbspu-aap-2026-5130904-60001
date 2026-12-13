#include "shape_func.hpp"
#include "math_oper.hpp"
#include <iostream>

namespace manokhin {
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

  void isotropScale(CompositeFigure &figure, point_t const p, const double k) {
    isotropScale(figure.data(), figure.size(), p, k);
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

  std::ostream &print(std::ostream &out, const CompositeFigure& figure) {
    return print(out, figure.data(), figure.size());
  }

}