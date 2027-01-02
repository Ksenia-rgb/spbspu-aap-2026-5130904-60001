#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace kuryanov
{
  class Concave: public Shape
  {
  public:
    Concave(point_t a, point_t b, point_t center, point_t d);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(point_t oth) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    point_t a_;
    point_t b_;
    point_t cen_;
    point_t d_;
  };
}

#endif
