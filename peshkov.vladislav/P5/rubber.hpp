#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace peshkov {
  class Rubber: public Shape {
  public:
    Rubber(const point_t& outer, double outer_radius, const point_t& inner, double inner_radius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t outer_;
    double outer_radius_;
    point_t inner_;
    double inner_radius_;
  };
}

#endif
