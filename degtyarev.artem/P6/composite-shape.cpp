#include "composite-shape.hpp"

#include <cstddef>
#include <cstdlib>
#include <new>
#include <stdexcept>
#include <utility>

#include <shape.hpp>

namespace
{
  void destroyShape(degtyarev::Shape* shape) noexcept
  {
    void* const memory = dynamic_cast< void* >(shape);
    shape->~Shape();
    free(memory);
  }
}

degtyarev::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

degtyarev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  Shape** const arr = static_cast< Shape** >(malloc(other.size_ * sizeof(Shape*)));
  if (arr == nullptr)
  {
    throw std::bad_alloc();
  }
  size_t i = 0;
  try
  {
    for (; i < other.size_; ++i)
    {
      arr[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    for (size_t j = 0; j < i; ++j)
    {
      destroyShape(arr[j]);
    }
    free(arr);
    throw;
  }
  shapes_ = arr;
  size_ = other.size_;
}

degtyarev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(std::exchange(other.shapes_, nullptr)),
  size_(std::exchange(other.size_, 0))
{}

degtyarev::CompositeShape& degtyarev::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape temp(other);
  std::swap(size_, temp.size_);
  std::swap(shapes_, temp.shapes_);
  return *this;
}

degtyarev::CompositeShape& degtyarev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    shapes_ = std::exchange(other.shapes_, nullptr);
    size_ = std::exchange(other.size_, 0);
  }
  return *this;
}

degtyarev::CompositeShape::~CompositeShape() noexcept
{
  clear();
}

void degtyarev::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void degtyarev::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void degtyarev::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("bad index");
  }
  Shape* const temp = shape.clone();
  Shape** const arr = static_cast< Shape** >(malloc((size_ + 1) * sizeof(Shape*)));
  if (arr == nullptr)
  {
    destroyShape(temp);
    throw std::bad_alloc();
  }
  arr[index] = temp;
  for (size_t i = 0; i < index; ++i)
  {
    arr[i] = shapes_[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    arr[i + 1] = shapes_[i];
  }
  free(shapes_);
  shapes_ = arr;
  ++size_;
}

size_t degtyarev::CompositeShape::size() const noexcept
{
  return size_;
}

bool degtyarev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

degtyarev::Shape& degtyarev::CompositeShape::first() noexcept
{
  return get(0);
}

const degtyarev::Shape& degtyarev::CompositeShape::first() const noexcept
{
  return get(0);
}

degtyarev::Shape& degtyarev::CompositeShape::last() noexcept
{
  return get(size_ - 1);
}

const degtyarev::Shape& degtyarev::CompositeShape::last() const noexcept
{
  return get(size_ - 1);
}

degtyarev::Shape& degtyarev::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const degtyarev::Shape& degtyarev::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

degtyarev::Shape& degtyarev::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("index >= size_");
  }
  return get(index);
}

const degtyarev::Shape& degtyarev::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index >= size_");
  }
  return get(index);
}

void degtyarev::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("bad index");
  }

  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape** const arr = static_cast< Shape** >(malloc((size_ - 1) * sizeof(Shape*)));
  if (arr == nullptr)
  {
    throw std::bad_alloc();
  }

  for (size_t i = 0; i < index; ++i)
  {
    arr[i] = shapes_[i];
  }
  for (size_t i = index + 1; i < size_; ++i)
  {
    arr[i - 1] = shapes_[i];
  }
  destroyShape(shapes_[index]);
  free(shapes_);
  shapes_ = arr;
  --size_;
}

void degtyarev::CompositeShape::dropFirst()
{
  remove(0);
}

void degtyarev::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void degtyarev::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    destroyShape(shapes_[i]);
  }
  free(shapes_);
  shapes_ = nullptr;
  size_ = 0;
}
