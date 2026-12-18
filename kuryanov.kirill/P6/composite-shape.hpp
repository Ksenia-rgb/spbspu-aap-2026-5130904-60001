#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace kuryanov
{
  class CompositeShape
  {
  public:
    ~CompositeShape();
    CompositeShape();
    CompositeShape(const CompositeShape& rhs);
    CompositeShape(CompositeShape&& rhs) noexcept;
    CompositeShape& operator=(const CompositeShape& rhs);
    CompositeShape& operator=(CompositeShape&& rhs) noexcept;
    void preappend(const Shape& shp);
    void append(const Shape& shp);
    void add(const Shape& shp, size_t id);
    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    const Shape& at(size_t id) const;
    Shape& at(size_t id);
    const Shape& get(size_t id) const noexcept;
    Shape& get(size_t id) noexcept;
    void remove(size_t id);
    void dropFirst();
    void dropLast();
    void clear();
    size_t size() const;
    bool empty() const;


  private:
    Shape** shapes_;
    size_t size_;
  };

}

#endif
