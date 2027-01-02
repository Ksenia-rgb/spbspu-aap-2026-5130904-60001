#include "geo_figures.hpp"

namespace manokhin
{
  Rectangle::Rectangle(double width, double height, point_t pos):
    rect{width, height, pos}
  {}

  double Rectangle::getArea() const
  {
    return rect.width * rect.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{rect.width, rect.height, rect.pos};
  }

  void Rectangle::move(const point_t p)
  {
    rect.pos = p;
  }

  void Rectangle::move(const double x, const double y)
  {
    rect.pos.x += x;
    rect.pos.y += y;
  }

  void Rectangle::scale(const double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k must be greater than 0.");
    }
    rect.width *= k;
    rect.height *= k;
  }

  Shape * Rectangle::clone()
  {
    return new Rectangle(*this);
  }
}
