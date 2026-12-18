#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
  Rectangle::Rectangle(const double width, const double height, const point_t pos):
    rect_{width, height, pos}
  {
    if (!std::isfinite(width) or !std::isfinite(height) or width <= 0.0 or height <= 0.0)
    {
      throw std::invalid_argument("Invalid rectangle size");
    }
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(const point_t pos)
  {
    rect_.pos = pos;
  }

  void Rectangle::move(const double dx, const double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(const double factor)
  {
    if (!std::isfinite(factor) or factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    rect_.width *= factor;
    rect_.height *= factor;
  }
}
