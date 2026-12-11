#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <cstddef>

#include "shape.hpp"

namespace degtyarev
{
  class Polygon: public Shape
  {
  public:
    Polygon(const Polygon& other);
    Polygon(const point_t* points, size_t count);
    ~Polygon();
    Polygon& operator=(const Polygon& other) = delete;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t* points_;
    size_t count_;
    point_t getCenter() const;
  };
}

#endif
