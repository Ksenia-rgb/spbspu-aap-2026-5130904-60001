#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace nosov
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& pos, double a, double b);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    double a_;
    double b_;
    point_t pos_;
  };
}

#endif
