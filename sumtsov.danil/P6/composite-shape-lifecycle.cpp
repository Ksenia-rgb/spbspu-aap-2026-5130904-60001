#include "composite-shape.hpp"

#include <cstddef>
#include <utility>

sumtsov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

sumtsov::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      append(other.get(i));
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

sumtsov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  CompositeShape()
{
  swap(other);
}

sumtsov::CompositeShape::~CompositeShape()
{
  clear();
}

sumtsov::CompositeShape &sumtsov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

sumtsov::CompositeShape &sumtsov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

void sumtsov::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
