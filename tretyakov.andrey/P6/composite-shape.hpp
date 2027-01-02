#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace tretyakov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& rhs);
    CompositeShape(CompositeShape&& rhs) noexcept;
    CompositeShape& operator=(const CompositeShape& rhs);
    CompositeShape& operator=(CompositeShape&& rhs) noexcept;
    ~CompositeShape();

    void add(const Shape& shape, size_t pos);
    void preappend(const Shape& shape);
    void append(const Shape& shape);

    Shape& get(size_t pos);
    const Shape& get(size_t pos) const;
    Shape& at(size_t pos);
    const Shape& at(size_t pos) const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    size_t size() const;
    bool empty() const;

    void clear();
    void remove(size_t pos);
    void dropFirst();
    void dropLast();
  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
