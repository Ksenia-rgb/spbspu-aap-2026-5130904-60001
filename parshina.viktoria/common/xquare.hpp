#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace parshina
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t & pos, double diagonal);
    Shape * clone() const override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double coef) override;

  private:
    point_t pos_;
    double diagonal_;
  };
}

#endif
