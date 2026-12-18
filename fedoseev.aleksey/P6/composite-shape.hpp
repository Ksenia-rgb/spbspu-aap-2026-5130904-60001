#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../common/shape.hpp"
namespace fedoseev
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

    void append(Shape* shape);
    void preappend(Shape* shape);
    void add(size_t index, Shape* shape);

    Shape& first() noexcept;
    const Shape& first() const noexcept;
    Shape& last() noexcept;
    const Shape& last() const noexcept;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;

    bool remove(size_t index) noexcept;
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;

    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** shapes_;
    size_t size_;

    void swap(CompositeShape& other) noexcept;
  };
}

#endif
