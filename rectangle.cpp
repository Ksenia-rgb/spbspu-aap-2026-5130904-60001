#include "rectangle.hpp"
#include <stdexcept>

namespace efremenko
{
  Rectangle::Rectangle(double width, double height, const point_t &pos)
    : rect_{width, height, pos}
  {
    if (width <= 0.0 || height <= 0.0)
    {
      throw std::invalid_argument("Rectangle dimensions must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return rect_.width * rect_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rect_;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::move(const point_t &pos)
  {
    rect_.pos = pos;
  }

  void Rectangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive");
    }
    rect_.width *= coefficient;
    rect_.height *= coefficient;
  }
}
