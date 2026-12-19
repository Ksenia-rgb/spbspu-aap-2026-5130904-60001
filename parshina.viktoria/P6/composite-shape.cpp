#include "composite-shape.hpp"
#include <stdexcept>
#include <stdexcept>
#include "../common/shape.hpp"

parshina::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

parshina::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ != 0)
  {
    shapes_ = new Shape*[other.size_];
    try
    {
      for (size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
}

parshina::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

parshina::CompositeShape::~CompositeShape()
{
  clear();
}

parshina::CompositeShape& parshina::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    clear();
    shapes_ = copy.shapes_;
    size_ = copy.size_;
    copy.shapes_ = nullptr;
    copy.size_ = 0;
  }
  return *this;
}

parshina::CompositeShape& parshina::CompositeShape::operator=(CompositeShape&& other) noexcept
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

void parshina::CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete [] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t parshina::CompositeShape::size() const
{
  return size_;
}

bool parshina::CompositeShape::empty() const
{
  return size_ == 0;
}

void parshina::CompositeShape::add(size_t index, const Shape & shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid index");
  }

  Shape** const new_shapes = new Shape*[size_ + 1];
  try
  {
    new_shapes[index] = shape.clone();
  }
  catch (...)
  {
    delete [] new_shapes;
    throw;
  }

  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete [] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

void parshina::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void parshina::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

parshina::Shape& parshina::CompositeShape::get(size_t index)
{
  return *shapes_[index];
}

const parshina::Shape& parshina::CompositeShape::get(size_t index) const
{
  return *shapes_[index];
}

parshina::Shape& parshina::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return get(index);
}

const parshina::Shape& parshina::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return get(index);
}

parshina::Shape& parshina::CompositeShape::first()
{
  return at(0);
}

const parshina::Shape& parshina::CompositeShape::first() const
{
  return at(0);
}

parshina::Shape& parshina::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  return at(size_ - 1);
}

const parshina::Shape& parshina::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  return at(size_ - 1);
}

void parshina::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }

  Shape** new_shapes = nullptr;
  if (size_ > 1)
  {
    new_shapes = new Shape*[size_ - 1];
  }

  for (size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }

  delete shapes_[index];
  delete [] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void parshina::CompositeShape::dropFirst()
{
  remove(0);
}

void parshina::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Empty composite shape");
  }
  remove(size_ - 1);
}
