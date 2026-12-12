#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t rect_;
  };
}

#endif
