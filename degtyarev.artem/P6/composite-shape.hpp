#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include <shape.hpp>

namespace degtyarev
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape() noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& shape);
    void preappend(const Shape& shape);
    void add(size_t index, const Shape& shape);

    size_t size() const noexcept;
    bool empty() const noexcept;

    Shape& first() noexcept;
    const Shape& first() const noexcept;
    Shape& last() noexcept;
    const Shape& last() const noexcept;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
