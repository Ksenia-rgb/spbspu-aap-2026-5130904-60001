#include "composite-shape.hpp"
#include <stdexcept>
#include "../common/shape.hpp"

kotyurgina::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

kotyurgina::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.empty() ? nullptr : new Shape*[other.size_]{}),
  size_(other.size_)
{
  try
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

kotyurgina::CompositeShape::CompositeShape(CompositeShape&& other):
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

kotyurgina::CompositeShape::~CompositeShape()
{
  clear();
}

kotyurgina::CompositeShape& kotyurgina::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

kotyurgina::CompositeShape& kotyurgina::CompositeShape::operator=(CompositeShape&& other)
{
  if (this != &other)
  {
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

void kotyurgina::CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t kotyurgina::CompositeShape::size() const
{
  return size_;
}

bool kotyurgina::CompositeShape::empty() const
{
  return size_ == 0;
}

void kotyurgina::CompositeShape::swap(CompositeShape& other)
{
  Shape** const old_shapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = old_shapes;
  const size_t old_size = size_;
  size_ = other.size_;
  other.size_ = old_size;
}

kotyurgina::Shape& kotyurgina::CompositeShape::operator[](size_t index)
{
  return get(index);
}

const kotyurgina::Shape& kotyurgina::CompositeShape::operator[](size_t index) const
{
  return get(index);
}

void kotyurgina::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void kotyurgina::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void kotyurgina::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  Shape** const extended = new Shape*[size_ + 1];
  try
  {
    extended[index] = shape.clone();
  }
  catch (...)
  {
    delete[] extended;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    extended[i] = shapes_[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    extended[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = extended;
  ++size_;
}

kotyurgina::Shape& kotyurgina::CompositeShape::first()
{
  return at(0);
}

const kotyurgina::Shape& kotyurgina::CompositeShape::first() const
{
  return at(0);
}

kotyurgina::Shape& kotyurgina::CompositeShape::last()
{
  return at(size_ - 1);
}

const kotyurgina::Shape& kotyurgina::CompositeShape::last() const
{
  return at(size_ - 1);
}

kotyurgina::Shape& kotyurgina::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const kotyurgina::Shape& kotyurgina::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

kotyurgina::Shape& kotyurgina::CompositeShape::get(size_t index)
{
  return *shapes_[index];
}

const kotyurgina::Shape& kotyurgina::CompositeShape::get(size_t index) const
{
  return *shapes_[index];
}

void kotyurgina::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid removal index");
  }
  delete shapes_[index];
  for (size_t i = index; i < size_ - 1; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
}

void kotyurgina::CompositeShape::dropFirst()
{
  remove(0);
}

void kotyurgina::CompositeShape::dropLast()
{
  remove(size_ - 1);
}
