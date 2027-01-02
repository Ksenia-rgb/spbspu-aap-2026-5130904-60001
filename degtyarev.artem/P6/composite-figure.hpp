#ifndef COMPOSITE_FIGURE_HPP
#define COMPOSITE_FIGURE_HPP

#include <base-types.hpp>
#include <shape.hpp>

#include "composite-shape.hpp"

namespace degtyarev
{
  class CompositeFigure: public Shape, public CompositeShape
  {
  public:
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}

#endif
