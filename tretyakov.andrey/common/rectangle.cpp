#include "rectangle.hpp"
#include <stdexcept>

namespace tretyakov
{
  Rectangle::Rectangle(rectangle_t rectangle):
    rectangle_(rectangle)
  {
    if (rectangle_.width <= 0 || rectangle_.height <= 0)
    {
      throw std::invalid_argument("Rectangle: width and height should be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return rectangle_.width * rectangle_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_;
  }

  point_t Rectangle::getCenter() const
  {
    return rectangle_.pos;
  }

  void Rectangle::move(point_t new_pos)
  {
    rectangle_.pos = new_pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rectangle_.pos.x += dx;
    rectangle_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::logic_error("Scale coef must be positive");
    }
    rectangle_.width *= k;
    rectangle_.height *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
