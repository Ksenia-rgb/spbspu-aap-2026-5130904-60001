#include "geo_figures.hpp"
#include "math_oper.hpp"

namespace manokhin
{
  constexpr double STRAIGHT_ANGLE = 180.0;

  Regular::Regular(point_t center, size_t n, double a):
    center(center),
    n(n),
    a(a)
  {
    angle = STRAIGHT_ANGLE * (n - 2) / n;
    apothem = tan(angle / 2) * a / 2;
  }

  double Regular::getArea() const
  {
    return n * a * apothem / 2;
  }

  rectangle_t Regular::getFrameRect() const
  {
    return rectangle_t{manokhin::pythagoras(apothem, a) * 2, 2 * apothem, center};
  }

  void Regular::move(const point_t p)
  {
    center = p;
  }
  void Regular::move(const double x, const double y)
  {
    center.x += x;
    center.y += y;
  }
  void Regular::scale(const double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k must be greater than 0.");
    }
    a *= k;
    apothem *= k;
  }

  Shape * Regular::clone()
  {
    return new Regular(*this);
  }
}
