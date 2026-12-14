#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <stddef.h>

namespace kotyurgina
{
  class Shape;

  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other);
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other);

    void append(const Shape& shape);
    void clear();
    size_t size() const;
    bool empty() const;
    void swap(CompositeShape& other);

  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
