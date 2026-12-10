#ifndef RUBBER_HPP
#define RUBBER_HPP
#include "shape.hpp"
class Rubber: public Shape
{
public:
  Rubber(const point_t& outer, double outerRadius, const point_t& inner, double innerRadius);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t& pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;
private:
  point_t outer_;
  double outerRadius_;
  point_t inner_;
  double innerRadius_;
};
#endif
