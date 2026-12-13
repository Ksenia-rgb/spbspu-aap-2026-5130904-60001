#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

zakhvaev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

zakhvaev::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  shapes_ = new Shape*[other.size_]{};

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

zakhvaev::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

zakhvaev::CompositeShape::~CompositeShape()
{
  clear();
}

zakhvaev::CompositeShape& zakhvaev::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

zakhvaev::CompositeShape& zakhvaev::CompositeShape::operator=(CompositeShape&& other) noexcept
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

zakhvaev::Shape& zakhvaev::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }
  return *shapes_[index];
}

zakhvaev::Shape& zakhvaev::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

zakhvaev::Shape& zakhvaev::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const zakhvaev::Shape& zakhvaev::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

std::size_t zakhvaev::CompositeShape::size() const noexcept
{
  return size_;
}

bool zakhvaev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void zakhvaev::CompositeShape::insertClone(const Shape& shape, std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  Shape* newShape = shape.clone();
  Shape** newShapes = nullptr;

  try
  {
    newShapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete newShape;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    newShapes[i] = shapes_[i];
  }

  newShapes[index] = newShape;

  for (std::size_t i = index; i < size_; ++i)
  {
    newShapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = newShapes;
  ++size_;
}

void zakhvaev::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape index is out of range");
  }

  delete shapes_[index];

  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;

  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}
zakhvaev::Shape& zakhvaev::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const zakhvaev::Shape& zakhvaev::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void zakhvaev::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(0);
}

void zakhvaev::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void zakhvaev::CompositeShape::add(const Shape& shape, std::size_t index)
{
  insertClone(shape, index);
}

void zakhvaev::CompositeShape::append(const Shape& shape)
{
  insertClone(shape, size_);
}

void zakhvaev::CompositeShape::preappend(const Shape& shape)
{
  insertClone(shape, 0);
}

void zakhvaev::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }

  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

void zakhvaev::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
