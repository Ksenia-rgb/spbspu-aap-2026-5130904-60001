#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <cstring>

namespace efremenko {

CompositeShape::CompositeShape()
    : shapes_(nullptr), size_(0), capacity_(0) {}

CompositeShape::CompositeShape(const CompositeShape& other)
    : shapes_(nullptr), size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ > 0) {
        shapes_ = new Shape*[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            shapes_[i] = other.shapes_[i]->clone(); // Предполагается наличие виртуального метода clone в Shape
        }
    }
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept
    : shapes_(other.shapes_), size_(other.size_), capacity_(other.capacity_) {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

CompositeShape::~CompositeShape() {
    clear();
    delete[] shapes_;
}

CompositeShape& CompositeShape::operator=(const CompositeShape& other) {
    if (this != &other) {
        CompositeShape temp(other);
        std::swap(shapes_, temp.shapes_);
        std::swap(size_, temp.size_);
        std::swap(capacity_, temp.capacity_);
    }
    return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] shapes_;

        shapes_ = other.shapes_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.shapes_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

void CompositeShape::add(Shape* shape) {
    if (!shape) throw std::invalid_argument("Null pointer");
    if (size_ == capacity_) reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    shapes_[size_++] = shape;
}

void CompositeShape::prepend(Shape* shape) {
    if (!shape) throw std::invalid_argument("Null pointer");
    if (size_ == capacity_) reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
    std::memmove(&shapes_[1], &shapes_[0], size_ * sizeof(Shape*));
    shapes_[0] = shape;
    ++size_;
}

void CompositeShape::append(Shape* shape) {
    add(shape);
}

void CompositeShape::remove(size_t index) {
    if (index >= size_) throw std::out_of_range("Index out of range");
    delete shapes_[index];
    std::memmove(&shapes_[index], &shapes_[index + 1], (size_ - index - 1) * sizeof(Shape*));
    --size_;
}

void CompositeShape::popFirst() {
    if (empty()) throw std::logic_error("Empty composite shape");
    remove(0);
}

void CompositeShape::popLast() {
    if (empty()) throw std::logic_error("Empty composite shape");
    remove(size_ - 1);
}

void CompositeShape::clear() {
    for (size_t i = 0; i < size_; ++i) {
        delete shapes_[i];
    }
    size_ = 0;
}

size_t CompositeShape::size() const noexcept { return size_; }
bool CompositeShape::empty() const noexcept { return size_ == 0; }

Shape* CompositeShape::at(size_t index) const {
    if (index >= size_) throw std::out_of_range("Index out of range");
    return shapes_[index];
}

Shape* CompositeShape::operator[](size_t index) const {
    return shapes_[index];
}

double CompositeShape::getArea() const {
    double area = 0.0;
    for (size_t i = 0; i < size_; ++i) {
        area += shapes_[i]->getArea();
    }
    return area;
}

rectangle_t CompositeShape::getFrameRect() const {
    if (empty()) return {{0, 0}, 0, 0};

    rectangle_t frame = shapes_[0]->getFrameRect();
    double minX = frame.pos.x - frame.width / 2;
    double maxX = frame.pos.x + frame.width / 2;
    double minY = frame.pos.y - frame.height / 2;
    double maxY = frame.pos.y + frame.height / 2;

    for (size_t i = 1; i < size_; ++i) {
        frame = shapes_[i]->getFrameRect();
        minX = std::min(minX, frame.pos.x - frame.width / 2);
        maxX = std::max(maxX, frame.pos.x + frame.width / 2);
        minY = std::min(minY, frame.pos.y - frame.height / 2);
        maxY = std::max(maxY, frame.pos.y + frame.height / 2);
    }

    return {{ (minX + maxX) / 2, (minY + maxY) / 2 }, maxX - minX, maxY - minY };
}

void CompositeShape::move(const point_t& newPos) {
    rectangle_t frame = getFrameRect();
    double dx = newPos.x - frame.pos.x;
    double dy = newPos.y - frame.pos.y;
    move(dx, dy);
}

void CompositeShape::move(double dx, double dy) {
    for (size_t i = 0; i < size_; ++i) {
        shapes_[i]->move(dx, dy);
    }
}

void CompositeShape::scale(double coefficient) {
    if (coefficient <= 0) throw std::invalid_argument("Coefficient must be positive");
    rectangle_t frame = getFrameRect();
    for (size_t i = 0; i < size_; ++i) {
        shapes_[i]->scale(coefficient);
        shapes_[i]->move(frame.pos.x - shapes_[i]->getFrameRect().pos.x,
                         frame.pos.y - shapes_[i]->getFrameRect().pos.y);
    }
}

void CompositeShape::reallocate(size_t newCapacity) {
    Shape** newArr = new Shape*[newCapacity];
    std::memcpy(newArr, shapes_, size_ * sizeof(Shape*));
    delete[] shapes_;
    shapes_ = newArr;
    capacity_ = newCapacity;
}

}
