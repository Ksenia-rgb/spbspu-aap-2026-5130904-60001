#include <square.hpp>

#include <stdexcept>

alekseenko::Square::Square(const point_t & center, double side):
  center_(center),
  side_(side)
{
  if (side_ <= 0.0) {
    throw std::invalid_argument("Square side must be positive");
  }
}

double alekseenko::Square::getArea() const
{
  return side_ * side_;
}

alekseenko::rectangle_t alekseenko::Square::getFrameRect() const
{
  return {side_, side_, center_};
}

void alekseenko::Square::move(const point_t & target)
{
  center_ = target;
}

void alekseenko::Square::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void alekseenko::Square::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  side_ *= factor;
}
