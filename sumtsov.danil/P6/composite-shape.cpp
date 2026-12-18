#include "composite-shape.hpp"

#include <cstddef>
#include <stdexcept>

#include <shape.hpp>

void sumtsov::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("invalid insertion index");
  }

  Shape **const updated = new Shape *[size_ + 1];
  try
  {
    updated[index] = shape.clone();
  }
  catch (...)
  {
    delete[] updated;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    updated[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    updated[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = updated;
  ++size_;
}

void sumtsov::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void sumtsov::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

sumtsov::Shape &sumtsov::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const sumtsov::Shape &sumtsov::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

sumtsov::Shape &sumtsov::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid shape index");
  }
  return get(index);
}

const sumtsov::Shape &sumtsov::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid shape index");
  }
  return get(index);
}

sumtsov::Shape &sumtsov::CompositeShape::first()
{
  return at(0);
}

const sumtsov::Shape &sumtsov::CompositeShape::first() const
{
  return at(0);
}

sumtsov::Shape &sumtsov::CompositeShape::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const sumtsov::Shape &sumtsov::CompositeShape::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

void sumtsov::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("invalid removal index");
  }

  delete shapes_[index];
  for (std::size_t i = index; i < size_ - 1; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;

  if (empty())
  {
    clear();
  }
}

void sumtsov::CompositeShape::dropFirst()
{
  remove(0);
}

void sumtsov::CompositeShape::dropLast()
{
  remove(empty() ? 0 : size_ - 1);
}

void sumtsov::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t sumtsov::CompositeShape::size() const noexcept
{
  return size_;
}

bool sumtsov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
