#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace shapkin {
  class Ellipse: public Shape {
  public:
    Ellipse(const point_t & center, double radius_x, double radius_y);
    Shape * clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & point) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) noexcept override;

  private:
    point_t center_;
    double radius_x_;
    double radius_y_;
  };
}

#endif
