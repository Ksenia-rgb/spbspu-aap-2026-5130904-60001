#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace shapkin {
  class Rectangle: public Shape {
  public:
    Rectangle(double width, double height, const point_t & center);
    Shape * clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & point) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) noexcept override;

  private:
    double width_;
    double height_;
    point_t center_;
  };
}

#endif
