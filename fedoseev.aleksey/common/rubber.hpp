#ifndef RUBBER_HPP
#define RUBBER_HPP
#include "shape.hpp"

namespace fedoseev
{
  class Rubber: public Shape
  {
  public:
    Rubber(const point_t& inner_center, double inner_radius, const point_t& outer_center, double outer_radius);
    double getArea() const override;
    Shape* clone() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    point_t inner_center_;
    double inner_radius_;
    point_t outer_center_;
    double outer_radius_;
  };
}
#endif
