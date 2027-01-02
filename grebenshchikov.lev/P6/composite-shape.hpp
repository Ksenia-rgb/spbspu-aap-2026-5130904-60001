#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <stddef.h>
#include <iosfwd>
#include <base-types.hpp>
#include <shape.hpp>

namespace grebenshchikov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(size_t index, const Shape& shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

    void swap(CompositeShape& other) noexcept;
  private:
    Shape** shapes_;
    size_t size_;
  };

  std::ostream& print(std::ostream& out, const CompositeShape& shapes);
  void scale(CompositeShape& shapes, point_t pos, double factor);
}

#endif
