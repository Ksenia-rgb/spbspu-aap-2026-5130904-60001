#ifndef POLY_SHAPE_HPP
#define POLY_SHAPE_HPP
#include "../common/shape.hpp"
#include "comp-shape.hpp"

namespace zahovaev {
  class PolyShape : public Shape, public CompShape {
  public:
    void add(Shape* fig, size_t id) override;
    void add(CompShape&& fig, size_t id) override;

    void remove(size_t id) noexcept override;

    PolyShape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double x, double y) override;
    void scale(double k) override;
  private:
    void doFrameRect() noexcept;
    double x_max_, y_max_, x_min_, y_min_;
    double area_;
  };
}

#endif
