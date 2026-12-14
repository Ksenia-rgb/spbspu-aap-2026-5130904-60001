#ifndef SHAPE_HPP_FILE
#define SHAPE_HPP_FILE
#include "base-types.hpp"

class Shape
{
public:
  virtual ~Shape() = default;
  virtual Shape* clone() const = 0;
  virtual double getArea() const = 0;
  virtual rectangle_t getFrameRect() const = 0;
  virtual void move(point_t new_center) = 0;
  virtual void moveFor(double x, double y) = 0;
  virtual void scale(double k) = 0;
  virtual point_t getCenter() const = 0;
};
#endif
