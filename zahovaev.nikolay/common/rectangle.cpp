#include "rectangle.hpp"
#include "base-types.hpp"
#include <stdexcept>
#include <limits>

namespace zahovaev {
  Rectangle::Rectangle(point_t center, double width, double height):
    rectangle_({0, 0})
  {
    if (width <= 0 || height <= 0) {
      throw std::logic_error("Rectangle::Rectangle(): width and height must be greater then 0");
    }
    rectangle_ = {center, width, height};
  }

  Rectangle::Rectangle(const Rectangle& rhs):
    rectangle_(rhs.rectangle_)
  {}

  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }

  double Rectangle::getArea() const
  {
    if (rectangle_.width > std::numeric_limits< double >::max() / rectangle_.height) {
      throw std::logic_error("Rectangle::getArea(): Overflow");
    }
    return rectangle_.width * rectangle_.height;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_;
  }

  void Rectangle::move(point_t new_center)
  {
    rectangle_.pos = new_center;
  }

  void Rectangle::move(double x, double y)
  {
    isMoveCan(x, rectangle_.pos.x, y, rectangle_.pos.y);
    rectangle_.pos = {rectangle_.pos.x + x, rectangle_.pos.y + y};
  }

  void Rectangle::scale(double k)
  {
    try {
      isNotOverflow(rectangle_.width, k, umn);
      isNotOverflow(rectangle_.height, k, umn);
    } catch (...) {
      std::logic_error("Rectangle::scale(double): Overflow");
    }
    rectangle_.width *= k;
    rectangle_.height *= k;
  }
}
