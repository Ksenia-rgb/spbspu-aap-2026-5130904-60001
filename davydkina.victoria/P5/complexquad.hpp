#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include "shape.hpp"

class Complexquad : public Shape
{
public:
  Complexquad(point_t a, point_t b, point_t c, point_t d);

  double getArea() const override;
  rectangle_t getFrameRect() const override;

  void move(point_t pos) override;
  void move(double dx, double dy) override;

  void scale(double factor) override;

private:
  point_t a_;
  point_t b_;
  point_t c_;
  point_t d_;
  point_t center_;
};

#endif
