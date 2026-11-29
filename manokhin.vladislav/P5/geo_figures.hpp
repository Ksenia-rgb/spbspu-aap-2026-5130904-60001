#pragma once
#include "shape.hpp"
#include "base-types.hpp"

namespace  manokhin {
  struct Rectangle: Shape {
    Rectangle(const double width, const double height, const point_t pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move (const point_t p) override;
    void move (const double x, const double y) override;
    void scale (const double k) override;

    rectangle_t rect;
  };

  struct Polygon: Shape {
    Polygon(point_t * vertices, size_t size);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move (const point_t p) override;
    void move (const double x, const double y) override;
    void scale (const double k) override;

    point_t *vertices;
    point_t center;
    size_t size;
  };

  struct Regular: Shape {
    Regular(point_t center, size_t n, double a);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move (const point_t p) override;
    void move (const double x, const double y) override;
    void scale (const double k) override;

    point_t center;
    size_t n;
    double a, apothem, angle;
  };
}