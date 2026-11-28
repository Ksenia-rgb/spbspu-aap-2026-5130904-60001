#include "rectangle.hpp"

#include <stdexcept>

namespace degtyarev
{
  Rectangle::Rectangle(point_t leftBottom, point_t rightTop):
    rect_{rightTop.x - leftBottom.x,
      rightTop.y - leftBottom.y,
      {(rightTop.x + leftBottom.x) / 2, (rightTop.y + leftBottom.y) / 2}}
  {
    if ((rightTop.x <= leftBottom.x) || (rightTop.y <= leftBottom.y))
    {
      throw std::invalid_argument("invalid points: rightTop <= leftBottom");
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
