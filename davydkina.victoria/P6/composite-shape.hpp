#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "shape.hpp"
#include <cstddef>

class CompositeShape
{
public:
  CompositeShape();
  CompositeShape(const CompositeShape& other);
  CompositeShape(CompositeShape&& other) noexcept;

  CompositeShape& operator=(const CompositeShape& other);
  CompositeShape& operator=(CompositeShape&& other) noexcept;

  ~CompositeShape();

  void append(const Shape& figure);
  void preappend(const Shape& figure);
  void add(size_t index, const Shape& figure);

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
  void clear();

  size_t size() const;
  bool empty() const;

private:
  Shape** figures_;
  size_t size_;
};

#endif
