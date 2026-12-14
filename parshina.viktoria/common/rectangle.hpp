#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace parshina
{
  class Rectangle: public Shape
  {
  public:
    explicit Rectangle(const rectangle_t & rect);
    Shape * clone() const override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;
    void scale(double coef) override;

  private:
    rectangle_t rect_;
  };
}

#endif
