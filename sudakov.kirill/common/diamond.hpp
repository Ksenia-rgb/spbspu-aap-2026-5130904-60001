#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
  class Diamond: public Shape
  {
  public:
    Diamond(double d1, double d2, point_t pos);

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    double d1_;
    double d2_;
    point_t pos_;
  };
}

#endif
