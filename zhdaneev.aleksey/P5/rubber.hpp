#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace zhdaneev
{
  class Rubber final: public Shape
  {
  public:
    Rubber(const point_t & center, double innerRadius,
      const point_t & outerCenter, double outerRadius);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t center_;
    double innerRadius_;
    point_t outerCenter_;
    double outerRadius_;
  };
}

#endif
