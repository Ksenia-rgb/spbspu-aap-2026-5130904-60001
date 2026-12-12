#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <cstddef>
#include "base-types.hpp"

namespace sudakov
{
  class Shape
  {
  public:
    virtual ~Shape() = default;

    static void* operator new(size_t bytes);
    static void operator delete(void* ptr) noexcept;
    virtual Shape* clone() const = 0;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
  };
}

#endif
