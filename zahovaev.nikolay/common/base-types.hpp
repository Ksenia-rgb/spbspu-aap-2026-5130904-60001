#ifndef BASE_TYPES_HPP_FILE
#define BASE_TYPES_HPP_FILE
#include <istream>

namespace zahovaev {
  struct point_t
  {
    double x, y;
    point_t operator+(const point_t& rhs) const;
    point_t operator-(const point_t& rhs) const;
    point_t operator*(const double& rhs) const;
    point_t& operator+=(const point_t& rhs);
    point_t& operator*=(const double& rhs);
  };

  std::istream& operator>>(std::istream& in, point_t& rhs);

  struct rectangle_t
  {
    point_t pos;
    double width, height;
  };
}
#endif
