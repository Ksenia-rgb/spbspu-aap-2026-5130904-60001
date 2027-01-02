#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>

#include <base-types.hpp>
#include <shape.hpp>

namespace degtyarev
{
  class Regular: public Shape
  {
  public:
    Regular(point_t center, point_t vertex, size_t count);

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double radius_;
    double angle_;
    size_t count_;
  };
}

#endif
