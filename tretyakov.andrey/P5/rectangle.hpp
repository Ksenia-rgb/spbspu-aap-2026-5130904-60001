#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace tretyakov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t lt_botoom, point_t rt_top);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  private:
    rectangle_t rectangle;
  };
}

#endif