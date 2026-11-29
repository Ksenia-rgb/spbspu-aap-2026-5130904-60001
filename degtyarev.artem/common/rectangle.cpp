#include "rectangle.hpp"

#include <stdexcept>

namespace degtyarev
{
  Rectangle::Rectangle(point_t left_bottom, point_t right_top):
    rect_{right_top.x - left_bottom.x, right_top.y - left_bottom.y,
        {(right_top.x + left_bottom.x) / 2, (right_top.y + left_bottom.y) / 2}}
  {
    if ((right_top.x <= left_bottom.x) || (right_top.y <= left_bottom.y))
    {
      throw std::invalid_argument("invalid points: right_top <= left_bottom");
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

  void Rectangle::move(point_t pos)
  {
    rect_.pos = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    rect_.pos.x += dx;
    rect_.pos.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k <= 0");
    }
    rect_.height *= k;
    rect_.width *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
