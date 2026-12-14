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
    Shape& operator[](size_t index);
    const Shape& operator[](size_t index) const;

    void append(const Shape& shape);
    void clear();
    size_t size() const;
    bool empty() const;
    void swap(CompositeShape& other);
    void preappend(const Shape& shape);
    void add(size_t index, const Shape& shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;
    void remove(size_t index);
    void dropFirst();
    void dropLast();

  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
