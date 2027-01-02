#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <utility>

#include <shape.hpp>

namespace degtyarev
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    virtual ~CompositeShape() noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void add(size_t index, const Shape& shape);
    void add(size_t index, const CompositeShape& other);
    void add(size_t index, CompositeShape&& other);
    CompositeShape add(size_t index, const Shape& shape) const;
    CompositeShape add(size_t index, const CompositeShape& other) const;
    CompositeShape add(size_t index, CompositeShape&& other) const;

    size_t merge(const Shape& shape);
    size_t merge(const CompositeShape& other);
    size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, size_t > merge(const Shape& shape) const;
    std::pair< CompositeShape, size_t > merge(const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > merge(CompositeShape&& other) const;

    size_t premerge(const Shape& shape);
    size_t premerge(const CompositeShape& other);
    size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, size_t > premerge(const Shape& shape) const;
    std::pair< CompositeShape, size_t > premerge(const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > premerge(CompositeShape&& other) const;

    size_t mergeAt(size_t index, const Shape& shape);
    size_t mergeAt(size_t index, const CompositeShape& other);
    size_t mergeAt(size_t index, CompositeShape&& other);
    std::pair< CompositeShape, size_t > mergeAt(size_t index, const Shape& shape) const;
    std::pair< CompositeShape, size_t > mergeAt(size_t index, const CompositeShape& other) const;
    std::pair< CompositeShape, size_t > mergeAt(size_t index, CompositeShape&& other) const;

    size_t merge();
    std::pair< CompositeShape, size_t > merge() const;

    size_t size() const noexcept;
    bool empty() const noexcept;
    bool isFirst(size_t index) const noexcept;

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

    bool contains(const CompositeShape& other) const noexcept;
    void checkIndex(size_t index) const;
    void insert(size_t index, Shape* const* shapes, size_t count);
    size_t find(const Shape& shape, size_t end) const noexcept;
  };
}

#endif
