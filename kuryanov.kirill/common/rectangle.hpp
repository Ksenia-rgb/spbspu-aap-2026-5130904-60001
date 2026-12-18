#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace kuryanov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(point_t oth) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    rectangle_t rect_;
  };
}

#endif
