#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace tretyakov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(rectangle_t rectangle);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    point_t getCenter() const override;
    void move(point_t new_pos) override;
    void move(double dx, double dy) override;
    Shape* clone() const override;
    void scale(double k) override;
  private:
    rectangle_t rectangle_;
  };
}

#endif
