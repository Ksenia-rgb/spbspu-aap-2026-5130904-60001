#include "diamond.hpp"
#include <cmath>
#include <stdexcept>

Diamond::Diamond(const point_t &pos, double width, double height)
    : pos_(pos), width_(width), height_(height) {
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(width) ||
      !std::isfinite(height) || width <= 0 || height <= 0) {
    throw std::invalid_argument("Invalid diamond");
  }
}

double Diamond::getArea() const {
  constexpr double half = 0.5;
  return width_ * height_ * half;
}

rectangle_t Diamond::getFrameRect() const { return {width_, height_, pos_}; }

void Diamond::move(const point_t &pos) { move(pos.x - pos_.x, pos.y - pos_.y); }

void Diamond::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void Diamond::scale(double factor) {
  if (!std::isfinite(factor) || factor <= 0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  width_ *= factor;
  height_ *= factor;
}
