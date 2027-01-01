#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace shapkin {
  class CompositeShape: public Shape {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape() override;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;

    Shape * clone() const override;
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t & point) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double factor) noexcept override;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(size_t index, const Shape & shape);

    Shape & first() noexcept;
    const Shape & first() const noexcept;
    Shape & last() noexcept;
    const Shape & last() const noexcept;
    Shape & at(size_t index);
    const Shape & at(size_t index) const;
    Shape & get(size_t index) noexcept;
    const Shape & get(size_t index) const noexcept;

    void remove(size_t index);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape ** shapes_ = nullptr;
    size_t size_ = 0;

    void erase(size_t index) noexcept;
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
