#include <triangle.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace alekseenko {
  const double half = 0.5;
  const double vertex_count = 3.0;
}

alekseenko::Triangle::Triangle(const point_t & first, const point_t & second, const point_t & third):
  first_(first),
  second_(second),
  third_(third)
{
  if (getCrossProduct() == 0.0) {
    throw std::invalid_argument("Triangle vertices must not lie on one line");
  }
}

double alekseenko::Triangle::getArea() const
{
  return std::abs(getCrossProduct()) * half;
}

alekseenko::rectangle_t alekseenko::Triangle::getFrameRect() const
{
  const double min_x = std::min(first_.x, std::min(second_.x, third_.x));
  const double max_x = std::max(first_.x, std::max(second_.x, third_.x));
  const double min_y = std::min(first_.y, std::min(second_.y, third_.y));
  const double max_y = std::max(first_.y, std::max(second_.y, third_.y));
  const point_t center = {(min_x + max_x) * half, (min_y + max_y) * half};
  return {max_x - min_x, max_y - min_y, center};
}

void alekseenko::Triangle::move(const point_t & target)
{
  const point_t center = getCenter();
  move(target.x - center.x, target.y - center.y);
}

void alekseenko::Triangle::move(double dx, double dy)
{
  first_.x += dx;
  first_.y += dy;
  second_.x += dx;
  second_.y += dy;
  third_.x += dx;
  third_.y += dy;
}

void alekseenko::Triangle::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center = getCenter();
  first_.x = center.x + ((first_.x - center.x) * factor);
  first_.y = center.y + ((first_.y - center.y) * factor);
  second_.x = center.x + ((second_.x - center.x) * factor);
  second_.y = center.y + ((second_.y - center.y) * factor);
  third_.x = center.x + ((third_.x - center.x) * factor);
  third_.y = center.y + ((third_.y - center.y) * factor);
}

double alekseenko::Triangle::getCrossProduct() const
{
  const double first_to_second_x = second_.x - first_.x;
  const double first_to_second_y = second_.y - first_.y;
  const double first_to_third_x = third_.x - first_.x;
  const double first_to_third_y = third_.y - first_.y;
  return (first_to_second_x * first_to_third_y) - (first_to_third_x * first_to_second_y);
}

alekseenko::point_t alekseenko::Triangle::getCenter() const
{
  const double center_x = (first_.x + second_.x + third_.x) / vertex_count;
  const double center_y = (first_.y + second_.y + third_.y) / vertex_count;
  return {center_x, center_y};
}
