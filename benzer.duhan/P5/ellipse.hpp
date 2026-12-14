#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace benzer
{
  class Ellipse : public Shape
  {
  public:
    Ellipse(double radiusX, double radiusY, const point_t& position);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    double radiusX_;
    double radiusY_;
    point_t position_;
  };
}

#endif
