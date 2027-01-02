#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "shape.hpp"

namespace tretyakov
{
  class Triangle: public Shape
  {
  public:
    Triangle(point_t a, point_t b, point_t c);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    point_t getCenter() const override;
    void move(point_t new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;
    void scale(double k) override;
  private:
    point_t a_;
    point_t b_;
    point_t c_;
  };
}

#endif
