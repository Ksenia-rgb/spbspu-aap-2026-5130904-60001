#ifndef PARSHINA_P5_BASE_TYPES_HPP
#define PARSHINA_P5_BASE_TYPES_HPP

namespace parshina
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };
}

#endif
