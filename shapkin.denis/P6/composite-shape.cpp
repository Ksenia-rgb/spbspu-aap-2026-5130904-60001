#include "composite-shape.hpp"
#include <cstdlib>
#include <new>
#include <stdexcept>
#include <utility>
#include "../common/shape-utils.hpp"

namespace shapkin {
  namespace {
    void destroyShape(Shape * shape) noexcept
    {
      void * const memory = dynamic_cast<void *>(shape);
      shape->~Shape();
      std::free(memory);
    }

    Shape ** allocateArray(size_t size)
    {
      void * const memory = std::malloc(size * sizeof(Shape *));
      if (memory == nullptr) {
        throw std::bad_alloc();
      }
      return static_cast<Shape **>(memory);
    }
  }
}

shapkin::CompositeShape::CompositeShape(const CompositeShape & other):
  Shape()
{
  try {
    for (size_t i = 0; i < other.size_; ++i) {
      append(*other.shapes_[i]);
    }
  } catch (...) {
    clear();
    throw;
  }
}

shapkin::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  Shape()
{
  swap(other);
}

shapkin::CompositeShape::~CompositeShape()
{
  clear();
}

shapkin::CompositeShape & shapkin::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other) {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

shapkin::CompositeShape & shapkin::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

shapkin::Shape * shapkin::CompositeShape::clone() const
{
  void * const memory = std::malloc(sizeof(CompositeShape));
  if (memory == nullptr) {
    throw std::bad_alloc();
  }
  try {
    return new (memory) CompositeShape(*this);
  } catch (...) {
    std::free(memory);
    throw;
  }
}

double shapkin::CompositeShape::getArea() const noexcept
{
  double area = 0.0;
  for (size_t i = 0; i < size_; ++i) {
    area += shapes_[i]->getArea();
  }
  return area;
}

shapkin::rectangle_t shapkin::CompositeShape::getFrameRect() const noexcept
{
  return getCommonFrame(shapes_, size_);
}

void shapkin::CompositeShape::move(const point_t & point) noexcept
{
  const point_t center = getFrameRect().pos;
  move(point.x - center.x, point.y - center.y);
}

void shapkin::CompositeShape::move(double dx, double dy) noexcept
{
  for (size_t i = 0; i < size_; ++i) {
    shapes_[i]->move(dx, dy);
  }
}

void shapkin::CompositeShape::scale(double factor) noexcept
{
  const point_t center = getFrameRect().pos;
  for (size_t i = 0; i < size_; ++i) {
    scaleAbout(*shapes_[i], center, factor);
  }
}

void shapkin::CompositeShape::preappend(const Shape & shape)
{
  add(0, shape);
}

void shapkin::CompositeShape::append(const Shape & shape)
{
  add(size_, shape);
}

void shapkin::CompositeShape::add(size_t index, const Shape & shape)
{
  if (index > size_) {
    throw std::out_of_range("Invalid index");
  }

  Shape * const copy = shape.clone();
  Shape ** shapes = nullptr;
  try {
    shapes = allocateArray(size_ + 1);
  } catch (...) {
    destroyShape(copy);
    throw;
  }

  for (size_t i = 0; i < index; ++i) {
    shapes[i] = shapes_[i];
  }
  shapes[index] = copy;
  for (size_t i = index; i < size_; ++i) {
    shapes[i + 1] = shapes_[i];
  }

  std::free(static_cast<void *>(shapes_));
  shapes_ = shapes;
  ++size_;
}

shapkin::Shape & shapkin::CompositeShape::first() noexcept
{
  return *shapes_[0];
}

const shapkin::Shape & shapkin::CompositeShape::first() const noexcept
{
  return *shapes_[0];
}

shapkin::Shape & shapkin::CompositeShape::last() noexcept
{
  return *shapes_[size_ - 1];
}

const shapkin::Shape & shapkin::CompositeShape::last() const noexcept
{
  return *shapes_[size_ - 1];
}

shapkin::Shape & shapkin::CompositeShape::at(size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[index];
}

const shapkin::Shape & shapkin::CompositeShape::at(size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[index];
}

shapkin::Shape & shapkin::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const shapkin::Shape & shapkin::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void shapkin::CompositeShape::remove(size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Invalid index");
  }

  erase(index);
}

void shapkin::CompositeShape::dropFirst() noexcept
{
  if (!empty()) {
    erase(0);
  }
}

void shapkin::CompositeShape::dropLast() noexcept
{
  if (!empty()) {
    erase(size_ - 1);
  }
}

void shapkin::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i) {
    destroyShape(shapes_[i]);
  }
  std::free(static_cast<void *>(shapes_));
  shapes_ = nullptr;
  size_ = 0;
}

size_t shapkin::CompositeShape::size() const noexcept
{
  return size_;
}

bool shapkin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void shapkin::CompositeShape::erase(size_t index) noexcept
{
  destroyShape(shapes_[index]);
  for (size_t i = index + 1; i < size_; ++i) {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

void shapkin::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
