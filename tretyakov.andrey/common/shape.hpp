#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace tretyakov
{
  class Shape
  {
  public:
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual point_t getCenter() const = 0;
    virtual void move(point_t new_pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double k) = 0;
    virtual Shape* clone() const = 0;
    virtual ~Shape() = default;
  };
}

#endif
