#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace benzer
{
  class Rubber : public Shape
  {
  public:
    Rubber(double outerRadius, double innerRadius,
      const point_t& outerPosition, const point_t& innerPosition);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    double outerRadius_;
    double innerRadius_;
    point_t outerPosition_;
    point_t innerPosition_;
  };
}

#endif
