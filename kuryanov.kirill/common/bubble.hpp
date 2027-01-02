#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace kuryanov
{
  class Bubble: public Shape
  {
  public:
    Bubble(point_t circle_center, double radius, point_t bubble_center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(point_t oth) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    double r_;
    point_t circle_cen_;
    point_t bubble_cen_;
  };
}

#endif
