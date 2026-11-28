#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"

namespace degtyarev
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

    // Фигуры добавляются копиями (через clone). add бросает std::out_of_range при index > size().
    void append(const Shape& shape);
    void preappend(const Shape& shape);
    void add(size_t index, const Shape& shape);

    size_t size() const;
    bool empty() const;

    // first и last: фигура не должна быть пустой. get не проверяет индекс.
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& get(size_t index);
    const Shape& get(size_t index) const;
    // at бросает std::out_of_range при index >= size().
    Shape& at(size_t index);
    const Shape& at(size_t index) const;

    // remove, dropFirst и dropLast бросают std::out_of_range, если такой фигуры нет.
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear();

  private:
    Shape** shapes_;
    size_t size_;
  };
}

#endif
