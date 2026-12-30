#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "shape.hpp"

namespace efremenko {

class CompositeShape : public Shape {
public:
    explicit CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void add(Shape* shape);
    void prepend(Shape* shape);
    void append(Shape* shape);

    void remove(size_t index);
    void popFirst();
    void popLast();
    void clear();

    size_t size() const noexcept;
    bool empty() const noexcept;

    Shape* at(size_t index) const;
    Shape* operator[](size_t index) const;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t& newPos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

private:
    Shape** shapes_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t newCapacity);
};

}

#endif
