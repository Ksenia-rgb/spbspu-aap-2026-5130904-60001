#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include <shape.hpp>

namespace sumtsov
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t &pos, double radius_x, double radius_y);
    Ellipse *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &target) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double radius_x_;
    double radius_y_;
  };
}

#endif
