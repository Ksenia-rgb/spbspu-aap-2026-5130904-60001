#include "rubber.hpp"

#include <stdexcept>

benzer::Rubber::Rubber(double outerRadius, double innerRadius,
  const point_t& outerPosition, const point_t& innerPosition):
  outerRadius_(outerRadius),
  innerRadius_(innerRadius),
  outerPosition_(outerPosition),
  innerPosition_(innerPosition)
{
  const double dx = outerPosition.x - innerPosition.x;
  const double dy = outerPosition.y - innerPosition.y;
  const double distanceSquared = dx * dx + dy * dy;
  const double maxDistance = outerRadius - innerRadius;

  if (outerRadius <= 0.0 || innerRadius <= 0.0 ||
      innerRadius >= outerRadius || distanceSquared <= 0.0 ||
      distanceSquared > maxDistance * maxDistance)
  {
    throw std::invalid_argument("Invalid rubber dimensions");
  }
}

double benzer::Rubber::getArea() const
{
  return 3.14159265358979323846 *
    (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

benzer::rectangle_t benzer::Rubber::getFrameRect() const
{
  return {2.0 * outerRadius_, 2.0 * outerRadius_, outerPosition_};
}

void benzer::Rubber::move(const point_t& point)
{
  const double dx = point.x - outerPosition_.x;
  const double dy = point.y - outerPosition_.y;

  move(dx, dy);
}

void benzer::Rubber::move(double dx, double dy)
{
  outerPosition_.x += dx;
  outerPosition_.y += dy;
  innerPosition_.x += dx;
  innerPosition_.y += dy;
}

void benzer::Rubber::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  innerPosition_.x = outerPosition_.x +
    (innerPosition_.x - outerPosition_.x) * coefficient;
  innerPosition_.y = outerPosition_.y +
    (innerPosition_.y - outerPosition_.y) * coefficient;

  outerRadius_ *= coefficient;
  innerRadius_ *= coefficient;
}
