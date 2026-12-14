#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

CompositeShape::CompositeShape():
  figures_(nullptr),
  size_(0)
{}

CompositeShape::~CompositeShape()
{
  clear();
}

size_t CompositeShape::size() const
{
  return size_;
}

bool CompositeShape::empty() const
{
  return size_ == 0;
}

void CompositeShape::append(const Shape& figure)
{
  add(size_, figure);
}

void CompositeShape::preappend(const Shape& figure)
{
  add(0, figure);
}

void CompositeShape::add(size_t index, const Shape& figure)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid index");
  }

  Shape** newFigures = new Shape*[size_ + 1];

  for (size_t i = 0; i < index; ++i)
  {
    newFigures[i] = figures_[i];
  }

  newFigures[index] = figure.clone();

  for (size_t i = index; i < size_; ++i)
  {
    newFigures[i + 1] = figures_[i];
  }

  delete[] figures_;
  figures_ = newFigures;
  ++size_;
}

Shape& CompositeShape::get(size_t index)
{
  return *figures_[index];
}

const Shape& CompositeShape::get(size_t index) const
{
  return *figures_[index];
}

Shape& CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }

  return get(index);
}

const Shape& CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }

  return get(index);
}

Shape& CompositeShape::first()
{
  return at(0);
}

const Shape& CompositeShape::first() const
{
  return at(0);
}

Shape& CompositeShape::last()
{
  return at(size_ - 1);
}

const Shape& CompositeShape::last() const
{
  return at(size_ - 1);
}

void CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }

  delete figures_[index];

  for (size_t i = index; i + 1 < size_; ++i)
  {
    figures_[i] = figures_[i + 1];
  }

  --size_;
}

void CompositeShape::dropFirst()
{
  if (!empty())
  {
    remove(0);
  }
}

void CompositeShape::dropLast()
{
  if (!empty())
  {
    remove(size_ - 1);
  }
}

void CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete figures_[i];
  }

  delete[] figures_;
  figures_ = nullptr;
  size_ = 0;
}


CompositeShape::CompositeShape(const CompositeShape& other):
  figures_(nullptr),
  size_(0)
{
  for (size_t i = 0; i < other.size_; ++i)
  {
    append(other.get(i));
  }
}

CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  figures_(other.figures_),
  size_(other.size_)
{
  other.figures_ = nullptr;
  other.size_ = 0;
}

CompositeShape& CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);

    std::swap(figures_, temp.figures_);
    std::swap(size_, temp.size_);
  }

  return *this;
}

CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();

    figures_ = other.figures_;
    size_ = other.size_;

    other.figures_ = nullptr;
    other.size_ = 0;
  }

  return *this;
}
