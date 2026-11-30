#include "rubber.hpp"

#include <cmath>
#include <stdexcept>

#include "constants.hpp"

namespace zhdaneev
{
  Rubber::Rubber(const point_t & center, double innerRadius,
    const point_t & outerCenter, double outerRadius):
    center_(center),
    innerRadius_(innerRadius),
    outerCenter_(outerCenter),
    outerRadius_(outerRadius)
  {
    if (!(innerRadius > 0.0) || !(outerRadius > innerRadius))
    {
      throw std::invalid_argument("rubber radii must satisfy 0 < inner < outer");
    }
    const double distance = std::hypot(center.x - outerCenter.x, center.y - outerCenter.y);
    if (!(distance > 0.0))
    {
      throw std::invalid_argument("rubber circles must not be concentric");
    }
    if (distance + innerRadius > outerRadius)
    {
      throw std::invalid_argument("rubber inner circle must lie inside outer circle");
    }
  }

  double Rubber::getArea() const
  {
    return PI * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
  }

  rectangle_t Rubber::getFrameRect() const
  {
    return {2.0 * outerRadius_, 2.0 * outerRadius_, outerCenter_};
  }

  void Rubber::move(const point_t & p)
  {
    move(p.x - center_.x, p.y - center_.y);
  }

  void Rubber::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
    outerCenter_.x += dx;
    outerCenter_.y += dy;
  }

  void Rubber::scale(double factor)
  {
    if (!(factor > 0.0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    innerRadius_ *= factor;
    outerRadius_ *= factor;
    outerCenter_.x = center_.x + (outerCenter_.x - center_.x) * factor;
    outerCenter_.y = center_.y + (outerCenter_.y - center_.y) * factor;
  }
}
