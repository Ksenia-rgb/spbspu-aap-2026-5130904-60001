#ifndef SHAPE_HPP_FILE
#define SHAPE_HPP_FILE
#include "base-types.hpp"

class Shape
{
public:
  virtual ~Shape();
  virtual double getArea() const = 0;
  virtual rectangle_t getFrameRect() const = 0;
  virtual void move(point_t new_center) = 0;
  virtual void moveFor(double x, double y) = 0;
  virtual void scale(double k) = 0;
};
#endif
