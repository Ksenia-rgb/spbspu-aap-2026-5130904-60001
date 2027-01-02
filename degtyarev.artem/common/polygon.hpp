#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>

#include <base-types.hpp>
#include <shape.hpp>

namespace degtyarev
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(const point_t* points, size_t count);
    ~Polygon() noexcept;
    Polygon& operator=(const Polygon& other) = delete;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pos) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t* points_;
    size_t count_;
    point_t getCenter() const noexcept;
  };
}

#endif
