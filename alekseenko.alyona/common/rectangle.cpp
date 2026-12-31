#include <rectangle.hpp>

#include <stdexcept>

alekseenko::Rectangle::Rectangle(const point_t & center, double width, double height):
  center_(center),
  width_(width),
  height_(height)
{
  if ((width_ <= 0.0) || (height_ <= 0.0)) {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

double alekseenko::Rectangle::getArea() const
{
  return width_ * height_;
}

alekseenko::rectangle_t alekseenko::Rectangle::getFrameRect() const
{
  return {width_, height_, center_};
}

void alekseenko::Rectangle::move(const point_t & target)
{
  center_ = target;
}

void alekseenko::Rectangle::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void alekseenko::Rectangle::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}
