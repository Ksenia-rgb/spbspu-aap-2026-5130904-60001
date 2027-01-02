#include "composite-shape.hpp"

#include <cstddef>
#include <cstdlib>
#include <limits>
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
      const size_t pos = other.find(*other.shapes_[i], i);
      arr[i] = pos == i ? other.shapes_[i]->clone() : arr[pos];
    }
  }
  catch (...)
  {
    for (size_t j = 0; j < i; ++j)
    {
      if (other.isFirst(j))
      {
        destroyShape(arr[j]);
      }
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
  if (this != &other && !other.contains(*this))
  {
    CompositeShape temp(std::move(other));
    std::swap(shapes_, temp.shapes_);
    std::swap(size_, temp.size_);
  }
  return *this;
}

degtyarev::CompositeShape::~CompositeShape() noexcept
{
  clear();
}

bool degtyarev::CompositeShape::contains(const CompositeShape& other) const noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    const auto* nested = dynamic_cast< const CompositeShape* >(shapes_[i]);
    if (nested != nullptr && (nested == &other || nested->contains(other)))
    {
      return true;
    }
  }
  return false;
}

void degtyarev::CompositeShape::checkIndex(size_t index) const
{
  if (index > size_)
  {
    throw std::out_of_range("bad index");
  }
}

size_t degtyarev::CompositeShape::find(const Shape& shape, size_t end) const noexcept
{
  for (size_t i = 0; i < end; ++i)
  {
    if (shapes_[i] == &shape)
    {
      return i;
    }
  }
  return end;
}

void degtyarev::CompositeShape::insert(size_t index, Shape* const* shapes, size_t count)
{
  if (count == 0)
  {
    return;
  }
  if (count > std::numeric_limits< size_t >::max() / sizeof(Shape*) - size_)
  {
    throw std::bad_alloc();
  }
  Shape** const arr = static_cast< Shape** >(malloc((size_ + count) * sizeof(Shape*)));
  if (arr == nullptr)
  {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < index; ++i)
  {
    arr[i] = shapes_[i];
  }
  for (size_t i = 0; i < count; ++i)
  {
    arr[index + i] = shapes[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    arr[i + count] = shapes_[i];
  }
  free(shapes_);
  shapes_ = arr;
  size_ += count;
}

void degtyarev::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void degtyarev::CompositeShape::append(const CompositeShape& other)
{
  add(size_, other);
}

void degtyarev::CompositeShape::append(CompositeShape&& other)
{
  add(size_, std::move(other));
}

degtyarev::CompositeShape degtyarev::CompositeShape::append(const Shape& shape) const
{
  return add(size_, shape);
}

degtyarev::CompositeShape degtyarev::CompositeShape::append(const CompositeShape& other) const
{
  return add(size_, other);
}

degtyarev::CompositeShape degtyarev::CompositeShape::append(CompositeShape&& other) const
{
  return add(size_, std::move(other));
}

void degtyarev::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void degtyarev::CompositeShape::preappend(const CompositeShape& other)
{
  add(0, other);
}

void degtyarev::CompositeShape::preappend(CompositeShape&& other)
{
  add(0, std::move(other));
}

degtyarev::CompositeShape degtyarev::CompositeShape::preappend(const Shape& shape) const
{
  return add(0, shape);
}

degtyarev::CompositeShape degtyarev::CompositeShape::preappend(const CompositeShape& other) const
{
  return add(0, other);
}

degtyarev::CompositeShape degtyarev::CompositeShape::preappend(CompositeShape&& other) const
{
  return add(0, std::move(other));
}

void degtyarev::CompositeShape::add(size_t index, const Shape& shape)
{
  checkIndex(index);
  const size_t pos = find(shape, size_);
  if (pos != size_)
  {
    insert(index, shapes_ + pos, 1);
    return;
  }
  Shape* const temp = shape.clone();
  try
  {
    insert(index, &temp, 1);
  }
  catch (...)
  {
    destroyShape(temp);
    throw;
  }
}

void degtyarev::CompositeShape::add(size_t index, const CompositeShape& other)
{
  checkIndex(index);
  if (this == &other)
  {
    insert(index, shapes_, size_);
    return;
  }
  add(index, CompositeShape(other));
}

void degtyarev::CompositeShape::add(size_t index, CompositeShape&& other)
{
  checkIndex(index);
  if (other.contains(*this))
  {
    throw std::invalid_argument("cyclic composite");
  }
  insert(index, other.shapes_, other.size_);
  if (this != &other)
  {
    free(other.shapes_);
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
}

degtyarev::CompositeShape degtyarev::CompositeShape::add(size_t index, const Shape& shape) const
{
  checkIndex(index);
  CompositeShape result(*this);
  const size_t pos = find(shape, size_);
  result.add(index, pos == size_ ? shape : result.get(pos));
  return result;
}

degtyarev::CompositeShape degtyarev::CompositeShape::add(size_t index, const CompositeShape& other) const
{
  checkIndex(index);
  CompositeShape result(*this);
  result.add(index, this == &other ? result : other);
  return result;
}

degtyarev::CompositeShape degtyarev::CompositeShape::add(size_t index, CompositeShape&& other) const
{
  checkIndex(index);
  CompositeShape result(*this);
  result.add(index, std::move(this == &other ? result : other));
  return result;
}

size_t degtyarev::CompositeShape::size() const noexcept
{
  return size_;
}

bool degtyarev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

bool degtyarev::CompositeShape::isFirst(size_t index) const noexcept
{
  return index < size_ && find(*shapes_[index], index) == index;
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

  Shape* const removed = shapes_[index];
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  if (find(*removed, size_) == size_)
  {
    destroyShape(removed);
  }
  if (size_ == 0)
  {
    clear();
  }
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
  while (size_ != 0)
  {
    --size_;
    if (find(*shapes_[size_], size_) == size_)
    {
      destroyShape(shapes_[size_]);
    }
  }
  free(shapes_);
  shapes_ = nullptr;
}
