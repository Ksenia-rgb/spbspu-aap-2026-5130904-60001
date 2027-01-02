#ifndef SHAPE_HPP
#define SHAPE_HPP
#include "base-types.hpp"

namespace zahovaev {
  class Shape {
  public:
    virtual ~Shape() = default;
    virtual Shape* clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t new_center) = 0;
    virtual void move(double x, double y) = 0;
    virtual void scale(double k) = 0;
  protected:
    static double umn(double a, double b);
    static double slozh(double a, double b);
    static void isNotOverflow(double a, double b, double (*func)(double a, double b));
    static void isMoveCan(double x1, double x2, double y1, double y2);
  };
}
#endif
