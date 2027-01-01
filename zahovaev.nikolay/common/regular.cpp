#include "regular.hpp"
#include <cmath>
#include <stdexcept>
constexpr double pi = 3.14159265358979323846;

namespace zahovaev {
  Regular::Regular(size_t cnt_angles, double area, point_t center, double phi):
    center_(center),
    cnt_angles_(cnt_angles),
    x_max_(0),
    y_max_(0),
    x_min_(0),
    y_min_(0),
    area_(area)
  {
    double norm_phi = std::fmod(phi, 2 * pi / cnt_angles);
    if (norm_phi < 0) {
      norm_phi += 2 * pi / cnt_angles;
    }
    const double step = 2 * pi / cnt_angles;
    const double R = std::sqrt(2 * area / cnt_angles / std::sin(step));
    const double first_vertex_angle = pi / 2 - norm_phi + pi / cnt_angles;

    const double k_top = std::lround((pi / 2 - first_vertex_angle) / step);
    const double k_bottom = std::lround((3 * pi / 2 - first_vertex_angle) / step);
    const double k_right = std::lround((0.0 - first_vertex_angle) / step);
    const double k_left = std::lround((pi - first_vertex_angle) / step);

    const double right_angle = first_vertex_angle + k_right * step;
    const double left_angle = first_vertex_angle + k_left * step;
    const double top_angle = first_vertex_angle + k_top * step;
    const double bottom_angle = first_vertex_angle + k_bottom * step;
    x_max_ = center.x + R * std::cos(right_angle);
    y_max_ = center.y + R * std::sin(top_angle);
    x_min_ = center.x + R * std::cos(left_angle);
    y_min_ = center.y + R * std::sin(bottom_angle);
  }

  Regular::Regular(const Regular& rhs):
    center_(rhs.center_),
    cnt_angles_(rhs.cnt_angles_),
    x_max_(rhs.x_max_),
    y_max_(rhs.y_max_),
    x_min_(rhs.x_min_),
    y_min_(rhs.y_min_),
    area_(rhs.area_)
  {}

  Regular::Regular(Regular&& rhs) noexcept
  {
    std::swap(center_, rhs.center_);
    std::swap(cnt_angles_, rhs.cnt_angles_);
    std::swap(x_max_, rhs.x_max_);
    std::swap(y_max_, rhs.y_max_);
    std::swap(x_min_, rhs.x_min_);
    std::swap(y_min_, rhs.y_min_);
    std::swap(area_, rhs.area_);
  }

  Regular Regular::fabRegRadius(size_t cnt_angles, double radius, point_t center, double phi)
  {
    double area = 0;
    const double apophema = radius * std::cos(pi / cnt_angles);
    area = regularArea(cnt_angles, apophema);
    return Regular(cnt_angles, area, center, phi);
  }
  Regular Regular::fabRegApophema(size_t cnt_angles, double apophema, point_t center, double phi)
  {
    double area = 0;
    area = regularArea(cnt_angles, apophema);
    return Regular(cnt_angles, area, center, phi);
  }

  Regular Regular::fabRegLen(size_t cnt_angles, double len, point_t center, double phi)
  {
    double area = 0;
    const double apophema = len / std::tan(pi / cnt_angles) / 2;
    area = regularArea(cnt_angles, apophema);
    return Regular(cnt_angles, area, center, phi);
  }
  
  Regular* Regular::clone() const
  {
    return new Regular(*this);
  }

  double Regular::regularArea(size_t cnt_angles, double apophema)
  {
    return cnt_angles * apophema * pi / 2;
  }

  double Regular::getArea() const
  {
    return area_;
  }

  rectangle_t Regular::getFrameRect() const
  {
    return {{(x_max_ - x_min_) / 2 + x_min_, (y_max_ - y_min_) / 2 + y_min_}, x_max_ - x_min_, (y_max_ - y_min_)};
  }

  void Regular::move(point_t new_center)
  {
    this->move(new_center.x - center_.x, new_center.y - center_.y);
  }
  void Regular::move(double x, double y)
  {
    try {
      isMoveCan(x_max_, x, y_max_, y);
      isMoveCan(x_min_, x, y_min_, y);
    } catch (...) {
      throw std::logic_error("Regular::move(double, double): Overflow");
    }
    center_.x += x;
    center_.y += y;
    x_max_ += x;
    x_min_ += x;
    y_max_ += y;
    y_min_ += y;
  }
  void Regular::scale(double k)
  {
    try {
      isNotOverflow((x_max_ - center_.x) * k, center_.x, slozh);
      isNotOverflow((x_min_ - center_.x) * k, center_.x, slozh);
      isNotOverflow((y_max_ - center_.y) * k, center_.y, slozh);
      isNotOverflow((y_min_ - center_.y) * k, center_.y, slozh);
      isNotOverflow(area_, k * k, umn);
    } catch (...) {
      throw std::logic_error("Regular::scale(double): Overflow");
    }
    x_max_ = center_.x + (x_max_ - center_.x) * k;
    x_min_ = center_.x + (x_min_ - center_.x) * k;
    y_max_ = center_.y + (y_max_ - center_.y) * k;
    y_min_ = center_.y + (y_min_ - center_.y) * k;
    area_ *= k * k;
  }
}
