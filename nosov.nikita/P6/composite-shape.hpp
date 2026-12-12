#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace nosov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    Shape* const* data() noexcept;
    const Shape* const* data() const noexcept;
    void add(std::size_t index, const Shape& shape);
    void append(const Shape& shape);
    void preappend(const Shape& shape);

    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();

  private:
    Shape** shapes_;
    std::size_t size_;
  };
}

#endif
