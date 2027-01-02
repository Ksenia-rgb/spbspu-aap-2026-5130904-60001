#include "diamond.hpp"
#include <cmath>
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
  Diamond::Diamond(const double d1, const double d2, const point_t pos):
    d1_(d1),
    d2_(d2),
    pos_(pos)
  {
    if (!std::isfinite(d1) or !std::isfinite(d2) or d1 <= 0.0 or d2 <= 0.0)
    {
      throw std::invalid_argument("Invalid diamond diagonals");
    }
  }

  Shape* Diamond::clone() const
  {
    return new Diamond(*this);
  }

  double Diamond::getArea() const
  {
    return d1_ * d2_ / 2;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {d1_, d2_, pos_};
  }

  void Diamond::move(const point_t pos)
  {
    pos_ = pos;
  }

  void Diamond::move(const double dx, const double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Diamond::scale(const double factor)
  {
    if (!std::isfinite(factor) or factor <= 0.0)
    {
      throw std::invalid_argument("Invalid scale factor");
    }
    d1_ *= factor;
    d2_ *= factor;
  }
}
