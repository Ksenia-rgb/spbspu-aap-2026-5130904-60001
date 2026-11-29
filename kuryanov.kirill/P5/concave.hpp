#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"
namespace kuryanov
{
  double triangleArea(point_t p1, point_t p2, point_t p3);

  class Concave: public Shape
  {
  public:
    Concave(point_t a, point_t b, point_t center, point_t d);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(point_t oth) override;
    void scale(double k) override;
  private:
    point_t a_;
    point_t b_;
    point_t cen_;
    point_t d_;
  };
}

#endif