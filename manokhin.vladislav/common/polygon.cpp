#include <stdexcept>

#include "geo_figures.hpp"
#include "math_oper.hpp"

namespace manokhin
{
  constexpr double HALF = 0.5;
  constexpr double SIX = 6.0;

  Polygon::Polygon(point_t * vertices, size_t size):
    vertices(vertices),
    size(size)
  {
    double area = vertices[size - 1].x * vertices[0].y - vertices[size - 1].y * vertices[0].x;

    center = {(vertices[size - 1].x + vertices[0].x)
            * (vertices[size - 1].x * vertices[0].y - vertices[size - 1].y * vertices[0].x),
        (vertices[size - 1].y + vertices[0].y)
            * (vertices[size - 1].x * vertices[0].y - vertices[size - 1].y * vertices[0].x)};

    for (size_t i = 0; i < size - 1; i++)
    {
      area += vertices[i].x * vertices[i + 1].y - vertices[i].y * vertices[i + 1].x;

      center.x += (vertices[i].x + vertices[i + 1].x)
          * (vertices[i].x * vertices[i + 1].y - vertices[i].y * vertices[i + 1].x);
      center.y += (vertices[i].y + vertices[i + 1].y)
          * (vertices[i].x * vertices[i + 1].y - vertices[i].y * vertices[i + 1].x);
    }
    area *= HALF;

    center.x /= SIX * area;
    center.y /= SIX * area;
  }

  double Polygon::getArea() const
  {
    double area = vertices[size - 1].x * vertices[0].y - vertices[size - 1].y * vertices[0].x;
    for (size_t i = 0; i < size - 1; i++)
    {
      area += vertices[i].x * vertices[i + 1].y - vertices[i].y * vertices[i + 1].x;
    }
    return manokhin::abs(area) * HALF;
  }

  rectangle_t Polygon::getFrameRect() const
  {
    double top_y = vertices[0].y;
    double bottom_y = vertices[0].y;
    double left_x = vertices[0].x;
    double right_x = vertices[0].x;

    for (size_t i = 0; i < size; i++)
    {
      top_y = manokhin::max(top_y, vertices[i].y);
      bottom_y = manokhin::min(bottom_y, vertices[i].y);
      left_x = manokhin::min(left_x, vertices[i].x);
      right_x = manokhin::max(right_x, vertices[i].x);
    }

    const point_t pos = {(right_x + left_x) / 2, (top_y + bottom_y) / 2};
    return rectangle_t{right_x - left_x, top_y - bottom_y, pos};
  }

  void Polygon::move(const point_t p)
  {
    const double delta_x = p.x - center.x;
    const double delta_y = p.y - center.y;
    center.x = p.x;
    center.y = p.y;
    for (size_t i = 0; i < size; i++)
    {
      vertices[i].x += delta_x;
      vertices[i].y += delta_y;
    }
  }

  void Polygon::move(const double x, const double y)
  {
    center.x += x;
    center.y += y;
    for (size_t i = 0; i < size; i++)
    {
      vertices[i].x += x;
      vertices[i].y += y;
    }
  }

  void Polygon::scale(const double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k must be greater than 0.");
    }
    for (size_t i = 0; i < size; i++)
    {
      vertices[i].x = center.x + k * (vertices[i].x - center.x);
      vertices[i].y = center.y + k * (vertices[i].y - center.y);
    }
  }

  Shape * Polygon::clone()
  {
    return new Polygon(*this);
  }
}
