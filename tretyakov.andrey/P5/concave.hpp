#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"

namespace tretyakov
{
  class Concave: public Shape
  {
  public:
    Concave(point_t a, point_t b, point_t c, point_t d);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    point_t a_;
    point_t b_;
    point_t c_;
    point_t d_;
    point_t center_;
    double triangleArea(point_t p1, point_t p2, point_t p3) const;
  };
}

#endif