#ifndef BASE_TYPES_HPP_FILE
#define BASE_TYPES_HPP_FILE
struct point_t
{
  double x, y;
  point_t operator+(const point_t& rhs);
  point_t operator-(const point_t& rhs);
  point_t& operator+=(const point_t& rhs);
};

struct rectangle_t
{
  point_t pos;
  double width, height;
};
#endif
