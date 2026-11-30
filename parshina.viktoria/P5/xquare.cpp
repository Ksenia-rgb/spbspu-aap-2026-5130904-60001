#include "xquare.hpp"
#include <stdexcept>

parshina::Xquare::Xquare(const point_t & pos, double diagonal):
  pos_(pos),
  diagonal_(diagonal)
{
  if (diagonal_ <= 0.0)
  {
    throw std::invalid_argument("Invalid xquare");
  }
}

double parshina::Xquare::getArea() const
{
  return diagonal_ * diagonal_ / 2.0;
}

parshina::rectangle_t parshina::Xquare::getFrameRect() const
{
  return {diagonal_, diagonal_, pos_};
}

void parshina::Xquare::move(const point_t & pos)
{
  pos_ = pos;
}

void parshina::Xquare::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void parshina::Xquare::scale(double coef)
{
  if (coef <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }
  diagonal_ *= coef;
}
