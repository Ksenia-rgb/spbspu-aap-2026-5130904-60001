#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <base-types.hpp>
#include <shape.hpp>

namespace degtyarev
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t left_bottom, point_t right_top);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
