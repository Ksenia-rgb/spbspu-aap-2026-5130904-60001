#ifndef COMP_SHAPE_HPP
#define COMP_SHAPE_HPP
#include "../common/shape.hpp"
#include <cstddef>

namespace zahovaev {
  class CompShape {
  public:
    CompShape();
    CompShape(const CompShape& rhs);
    CompShape(CompShape&& rhs) noexcept;
    CompShape& operator=(const CompShape& rhs);
    CompShape& operator=(CompShape&& rhs) noexcept;
    ~CompShape() noexcept;


    void append(Shape* fig);
    void append(const CompShape& fig);
    void append(CompShape&& fig) noexcept;
    CompShape append(Shape* fig) const;
    CompShape append(const CompShape& fig) const;
    CompShape append(CompShape&& fig) const noexcept;

    void preappend(Shape* fig);
    void preappend(const CompShape& fig);
    void preappend(CompShape&& fig) noexcept;
    CompShape preappend(Shape* fig) const;
    CompShape preappend(const CompShape& fig) const;
    CompShape preappend(CompShape&& fig) const noexcept;

    void add(Shape* fig, size_t id);
    void add(const CompShape& fig, size_t id);
    void add(CompShape&& fig, size_t id) noexcept;
    CompShape add(Shape* fig) const;
    CompShape add(const CompShape& fig, size_t id) const;
    CompShape add(CompShape&& fig, size_t id) const noexcept;


    size_t merge(Shape* fig);
    size_t merge(const CompShape& fig);
    size_t merge(CompShape&& fig) noexcept;
    size_t merge() noexcept;
    CompShape merge(Shape* fig) const;
    CompShape merge(const CompShape& fig) const;
    CompShape merge(CompShape&& fig) const noexcept;
    CompShape merge() const;

    size_t premerge(Shape* fig);
    size_t premerge(const CompShape& fig);
    size_t premerge(CompShape&& fig) noexcept;
    size_t premerge() noexcept;
    CompShape premerge(Shape* fig) const;
    CompShape premerge(const CompShape& fig) const;
    CompShape premerge(CompShape&& fig) const noexcept;
    CompShape premerge() const;

    size_t mergeAt(Shape* fig, size_t id);
    size_t mergeAt(const CompShape& fig, size_t id);
    size_t mergeAt(CompShape&& fig, size_t id) noexcept;
    size_t mergeAt() noexcept;
    CompShape mergeAt(Shape* fig) const;
    CompShape mergeAt(const CompShape& fig, size_t id) const;
    CompShape mergeAt(CompShape&& fig, size_t id) const noexcept;
    CompShape mergeAt() const;
    

    Shape*& first();
    Shape* const& first() const;

    Shape*& last();
    Shape* const& last() const;

    Shape*& at(size_t id);
    Shape* const& at(size_t id) const;

    Shape*& get(size_t id) noexcept;
    Shape* const& get(size_t id) const noexcept;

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

    size_t getSize() const;
  private:
    Shape** figurs_;
    size_t size_;
    size_t capacity_;
  };
}
#endif
