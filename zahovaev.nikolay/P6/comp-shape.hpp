#ifndef COMP_SHAPE_HPP
#define COMP_SHAPE_HPP
#include "../common/shape.hpp"
#include <cstddef>

namespace zahovaev {
  class CompShape
  {
  public:
    CompShape();
    CompShape(const CompShape& rhs);
    CompShape(CompShape&& rhs) noexcept;
    CompShape& operator=(const CompShape& rhs);
    CompShape& operator=(CompShape&& rhs) noexcept;
    ~CompShape() noexcept;
    
    void append(const Shape* fig);
    void preappend(const Shape* fig);

    void add(const Shape* fig, size_t id);

    const Shape*& first();
    const Shape* const& first() const;

    const Shape*& last();
    const Shape* const& last() const;
    
    const Shape*& at(size_t id);
    const Shape* const& at(size_t id) const;

    const Shape*& get(size_t id) noexcept;
    const Shape*const& get(size_t id) const noexcept;

    void remove(size_t id) noexcept;
    void removeSafety(size_t id);

    void dropFirst() noexcept;
    void dropFirstSafety();

    void dropLast() noexcept;
    void dropLastSafety();

    void clear() noexcept;
    
    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;
    
    void reserve(size_t new_cap);
    void shrink();
  private:
    const Shape** figurs_;
    size_t size_;
    size_t capacity_;
  };
}
#endif
