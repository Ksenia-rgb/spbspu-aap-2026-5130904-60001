#ifndef GEO_FIGURES_HPP
#define GEO_FIGURES_HPP
#include "shape.hpp"
#include "base-types.hpp"

namespace manokhin
{
  struct Rectangle: Shape
  {
    Rectangle(double width, double height, point_t pos);

    Shape * clone() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double x, double y) override;
    void scale(double k) override;

    rectangle_t rect;
  };

  struct Polygon: Shape
  {
    Polygon(point_t *vertices, size_t size);

    Shape * clone() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double x, double y) override;
    void scale(double k) override;

    point_t *vertices;
    point_t center;
    size_t size;
  };

  struct Regular: Shape
  {
    Regular(point_t center, size_t n, double a);

    Shape * clone() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double x, double y) override;
    void scale(double k) override;

    point_t center;
    size_t n;
    double a, apothem, angle;
  };
}
#endif
