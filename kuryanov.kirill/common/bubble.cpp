#include "bubble.hpp"
#include <stdexcept>
#include "base-types.hpp"
#include "shape.hpp"

kuryanov::Bubble::Bubble(point_t circle_center, double radius, point_t bubble_center):
  r_(radius),
  circle_cen_(circle_center),
  bubble_cen_(bubble_center)
{
  if (radius < 0)
  {
    throw std::logic_error("invalid radius value");
  }
  if ((circle_cen_.x - bubble_cen_.x) * (circle_cen_.x - bubble_cen_.x)
              + (circle_cen_.y - bubble_cen_.y) * (circle_cen_.y - bubble_cen_.y)
          >= radius * radius
      || (circle_cen_.x == bubble_cen_.x && circle_cen_.y == bubble_cen_.y))
  {
    throw std::logic_error("invalid Center value");
  }
}
double kuryanov::Bubble::getArea() const
{
  constexpr double pi = 3.1415926;
  return pi * r_ * r_;
}
kuryanov::rectangle_t kuryanov::Bubble::getFrameRect() const
{
  const double diameter = r_ + r_;
  return {diameter, diameter, circle_cen_};
}
void kuryanov::Bubble::move(double dx, double dy)
{
  bubble_cen_.x += dx;
  bubble_cen_.y += dy;

  circle_cen_.x += dx;
  circle_cen_.y += dy;
}
void kuryanov::Bubble::move(point_t oth)
{
  move(oth.x - bubble_cen_.x, oth.y - bubble_cen_.y);
}
void kuryanov::Bubble::scale(double k)
{
  r_ *= k;
  circle_cen_.x = bubble_cen_.x + k * (circle_cen_.x - bubble_cen_.x);
  circle_cen_.y = bubble_cen_.y + k * (circle_cen_.y - bubble_cen_.y);
}
kuryanov::Shape* kuryanov::Bubble::clone() const
{
  return new Bubble(*this);
}

