#include "circle.hpp"

#include <stdexcept>

#include "constants.hpp"

namespace zhdaneev
{
  Circle::Circle(const point_t & center, double radius):
    center_(center),
    radius_(radius)
  {
    if (!(radius > 0.0))
    {
      throw std::invalid_argument("circle radius must be positive");
    }
  }

  double Circle::getArea() const
  {
    return PI * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {2.0 * radius_, 2.0 * radius_, center_};
  }

  void Circle::move(const point_t & p)
  {
    center_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double factor)
  {
    if (!(factor > 0.0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    radius_ *= factor;
  }
}
