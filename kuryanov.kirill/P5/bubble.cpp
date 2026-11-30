#include "bubble.hpp"
#include <stdexcept>
#include "base-types.hpp"

kuryanov::Bubble::Bubble(point_t circleCenter, double radius, point_t bubbleCenter):
  r_(radius),
  circle_cen_(circleCenter),
  bubble_cen_(bubbleCenter)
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
  return {2 * r_, 2 * r_, circle_cen_};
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
