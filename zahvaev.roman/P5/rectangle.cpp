// clang-format off
#include "rectangle.hpp"

#include <cmath>
#include <stdexcept>

zakhvaev::Rectangle::Rectangle(double width, double height, zakhvaev::point_t pos):
  rect_{width, height, pos}
{
  if (!std::isfinite(width) || !std::isfinite(height) || !(width > 0.0) ||
      !(height > 0.0))
  {
    throw std::invalid_argument("Rectangle dimensions must be positive and finite");
  }
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Rectangle position must be finite");
  }
}

double zakhvaev::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

zakhvaev::rectangle_t zakhvaev::Rectangle::getFrameRect() const
{
  return rect_;
}

void zakhvaev::Rectangle::move(const zakhvaev::point_t& point)
{
  rect_.pos = point;
}

void zakhvaev::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void zakhvaev::Rectangle::scale(double factor)
{
  if (!std::isfinite(factor) || !(factor > 0.0))
  {
    throw std::invalid_argument("Scale factor must be positive and finite");
  }

  const double scaled_width = rect_.width * factor;
  const double scaled_height = rect_.height * factor;
  if (!std::isfinite(scaled_width) || !std::isfinite(scaled_height))
  {
    throw std::overflow_error("Scaled rectangle dimensions are out of range");
  }

  rect_.width = scaled_width;
  rect_.height = scaled_height;
}
