#include "diamond.hpp"
#include <cmath>
#include <stdexcept>

peshkov::Diamond::Diamond(const point_t& pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  const bool valid_pos = std::isfinite(pos.x) && std::isfinite(pos.y);
  const bool valid_size = std::isfinite(width) && std::isfinite(height) && width > 0 && height > 0;
  if (!valid_pos || !valid_size) {
    throw std::invalid_argument("Invalid diamond");
  }
}

double peshkov::Diamond::getArea() const
{
  constexpr double half = 0.5;
  return width_ * height_ * half;
}

peshkov::rectangle_t peshkov::Diamond::getFrameRect() const
{
  return {width_, height_, pos_};
}

void peshkov::Diamond::move(const point_t& pos)
{
  move(pos.x - pos_.x, pos.y - pos_.y);
}

void peshkov::Diamond::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void peshkov::Diamond::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  width_ *= factor;
  height_ *= factor;
}
