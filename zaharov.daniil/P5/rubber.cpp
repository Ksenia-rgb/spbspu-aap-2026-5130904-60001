#include "rubber.hpp"
#include "base-types.hpp"
#include <stdexcept>
#include <algorithm>

namespace zaharov
{
  const double half = 2.0;

  Rubber::Rubber(double small_radius, double big_radius, p_t pos, p_t big_pos):
    small_radius_(small_radius),
    big_radius_(big_radius),
    pos_(pos),
    big_pos_(big_pos)
  {
    if (small_radius <= 0 || big_radius <= 0)
    {
      throw std::invalid_argument("Radius must be positive");
    }

    const double dist_sqr
        = (big_pos_.x - pos_.x) * (big_pos_.x - pos_.x) + (big_pos_.y - pos_.y) * (big_pos_.y - pos_.y);
    const double r_diff = big_radius_ - small_radius_;
    if (r_diff <= 0 || dist_sqr >= r_diff * r_diff)
    {
      throw std::invalid_argument("Small circle must be inside big circle");
    }
  }

  double Rubber::getArea() const
  {
    const double pi = 3.14;
    return pi * (big_radius_ * big_radius_ - small_radius_ * small_radius_);
  }

  rec_t Rubber::getFrameRect() const
  {
    const double small_min_x = pos_.x - small_radius_;
    const double small_max_x = pos_.x + small_radius_;
    const double small_min_y = pos_.y - small_radius_;
    const double small_max_y = pos_.y + small_radius_;

    const double min_x = std::min(small_min_x, big_pos_.x - big_radius_);
    const double max_x = std::max(small_max_x, big_pos_.x + big_radius_);
    const double min_y = std::min(small_min_y, big_pos_.y - big_radius_);
    const double max_y = std::max(small_max_y, big_pos_.y + big_radius_);

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const p_t center = {(min_x + max_x) / half, (min_y + max_y) / half};

    return {width, height, center};
  }

  void Rubber::move(p_t p)
  {
    const double dx = p.x - pos_.x;
    const double dy = p.y - pos_.y;
    move(dx, dy);
  }

  void Rubber::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
    big_pos_.x += dx;
    big_pos_.y += dy;
  }

  void Rubber::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    small_radius_ *= k;
    big_radius_ *= k;
    big_pos_.x = pos_.x + (big_pos_.x - pos_.x) * k;
    big_pos_.y = pos_.y + (big_pos_.y - pos_.y) * k;
  }
}
