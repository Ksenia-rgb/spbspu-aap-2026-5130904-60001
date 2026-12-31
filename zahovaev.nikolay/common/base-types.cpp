#include "base-types.hpp"
namespace zahovaev {
  point_t point_t::operator+(const point_t& rhs) const
  {
    return {x + rhs.x, y + rhs.y};
  }

  point_t point_t::operator-(const point_t& rhs) const
  {
    return {x - rhs.x, y - rhs.y};
  }

  point_t point_t::operator*(const double& rhs) const
  {
    return {x * rhs, y * rhs};
  }

  point_t& point_t::operator+=(const point_t& rhs)
  {
    x += rhs.x;
    y += rhs.y;
    return *this;
  }

  point_t& point_t::operator*=(const double& rhs)
  {
    x *= rhs;
    y *= rhs;
    return *this;
  }

  std::istream& operator>>(std::istream& in, point_t& rhs)
  {
    return in >> rhs.x >> rhs.y;
  }
}
