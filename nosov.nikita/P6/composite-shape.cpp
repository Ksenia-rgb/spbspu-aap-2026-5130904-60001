#include "composite-shape.hpp"
#include <utility>
#include <stdexcept>
#include <cstddef>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"

nosov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

nosov::CompositeShape::~CompositeShape()
{
  clear();
}

nosov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(other.size_)
{
  if (size_ == 0)
  {
    return;
  }

  shapes_ = new Shape*[size_]();

  try
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

nosov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

nosov::CompositeShape& nosov::CompositeShape::operator=(CompositeShape&& other) noexcept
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

nosov::CompositeShape& nosov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    std::swap(shapes_, temp.shapes_);
    std::swap(size_, temp.size_);
  }
  return *this;
}

void nosov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t nosov::CompositeShape::size() const noexcept
{
  return size_;
}

bool nosov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void nosov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range");
  }

  Shape** const new_shapes = new Shape*[size_ + 1];

  try
  {
    new_shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete[] new_shapes;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

void nosov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void nosov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

nosov::Shape& nosov::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const nosov::Shape& nosov::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

nosov::Shape& nosov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return get(index);
}

const nosov::Shape& nosov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return get(index);
}

nosov::Shape& nosov::CompositeShape::first()
{
  return at(0);
}

const nosov::Shape& nosov::CompositeShape::first() const
{
  return at(0);
}

nosov::Shape& nosov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  return get(size_ - 1);
}

const nosov::Shape& nosov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  return get(size_ - 1);
}

void nosov::CompositeShape::eraseUnchecked(std::size_t index)
{
  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape** const new_shapes = new Shape*[size_ - 1];

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }

  for (std::size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }

  delete shapes_[index];
  delete[] shapes_;

  shapes_ = new_shapes;
  --size_;
}

void nosov::CompositeShape::dropFirst()
{
  remove(0);
}

void nosov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  remove(size_ - 1);
}

nosov::Shape* const* nosov::CompositeShape::data() noexcept
{
  return shapes_;
}

const nosov::Shape* const* nosov::CompositeShape::data() const noexcept
{
  return shapes_;
}

void nosov::printShapes(const CompositeShape& shapes)
{
  printShapes(shapes.data(), shapes.size());
}

void nosov::scaleShapes(CompositeShape& shapes, const point_t& pos, double k)
{
  scaleShapes(shapes.data(), shapes.size(), pos, k);
}

nosov::rectangle_t nosov::getFrameRect(const CompositeShape& shapes)
{
  return getFrameRect(shapes.data(), shapes.size());
}
