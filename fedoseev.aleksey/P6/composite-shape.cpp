#include "composite-shape.hpp"

#include <cstdlib>
#include <stdexcept>
#include <utility>

static fedoseev::Shape** allocateShapes(size_t count)
{
  if (count == 0)
  {
    return nullptr;
  }
  void* const memory = std::malloc(count * sizeof(fedoseev::Shape*));
  if (!memory)
  {
    throw std::bad_alloc();
  }
  return static_cast< fedoseev::Shape** >(memory);
}

fedoseev::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

fedoseev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(allocateShapes(other.size_)),
  size_(0)
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

fedoseev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

fedoseev::CompositeShape::~CompositeShape()
{
  clear();
}

fedoseev::CompositeShape& fedoseev::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

fedoseev::CompositeShape& fedoseev::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  CompositeShape moved(std::move(other));
  swap(moved);
  return *this;
}

void fedoseev::CompositeShape::append(Shape* shape)
{
  add(size_, shape);
}

void fedoseev::CompositeShape::preappend(Shape* shape)
{
  add(0, shape);
}

void fedoseev::CompositeShape::add(size_t index, Shape* shape)
{
  if (!shape)
  {
    throw std::invalid_argument("Shape is null");
  }
  if (index > size_)
  {
    delete shape;
    throw std::out_of_range("Invalid shape index");
  }
  Shape** shapes = nullptr;
  try
  {
    shapes = allocateShapes(size_ + 1);
  }
  catch (...)
  {
    delete shape;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    shapes[i] = shapes_[i];
  }
  shapes[index] = shape;
  for (size_t i = index; i < size_; ++i)
  {
    shapes[i + 1] = shapes_[i];
  }
  std::free(shapes_);
  shapes_ = shapes;
  ++size_;
}

fedoseev::Shape& fedoseev::CompositeShape::first() noexcept
{
  return get(0);
}

const fedoseev::Shape& fedoseev::CompositeShape::first() const noexcept
{
  return get(0);
}

fedoseev::Shape& fedoseev::CompositeShape::last() noexcept
{
  return get(size_ - 1);
}

const fedoseev::Shape& fedoseev::CompositeShape::last() const noexcept
{
  return get(size_ - 1);
}

fedoseev::Shape& fedoseev::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const fedoseev::Shape& fedoseev::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

fedoseev::Shape& fedoseev::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const fedoseev::Shape& fedoseev::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

bool fedoseev::CompositeShape::remove(size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  return true;
}

void fedoseev::CompositeShape::dropFirst() noexcept
{
  remove(0);
}

void fedoseev::CompositeShape::dropLast() noexcept
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void fedoseev::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  std::free(shapes_);
  shapes_ = nullptr;
  size_ = 0;
}

size_t fedoseev::CompositeShape::size() const noexcept
{
  return size_;
}

bool fedoseev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void fedoseev::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
