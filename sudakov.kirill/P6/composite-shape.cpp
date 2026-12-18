#include "composite-shape.hpp"
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>
#include <shape.hpp>

namespace sudakov
{
  namespace
  {
    Shape** allocatePointers(const size_t count)
    {
      if (count == 0)
      {
        return nullptr;
      }
      Shape** const result = static_cast< Shape** >(std::malloc(count * sizeof(Shape*)));
      if (result == nullptr)
      {
        throw std::bad_alloc();
      }
      return result;
    }
  }

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(allocatePointers(other.size_))
  {
    try
    {
      while (size_ < other.size_)
      {
        shapes_[size_] = other.get(size_).clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    swap(other);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != std::addressof(other))
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != std::addressof(other))
    {
      clear();
      swap(other);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(const size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (size_ == std::numeric_limits< size_t >::max() / sizeof(Shape*))
    {
      throw std::length_error("Too many shapes");
    }
    std::unique_ptr< Shape > copy(shape.clone());
    Shape** const result = allocatePointers(size_ + 1);
    for (size_t i = 0; i < index; ++i)
    {
      result[i] = shapes_[i];
    }
    result[index] = copy.release();
    for (size_t i = index; i < size_; ++i)
    {
      result[i + 1] = shapes_[i];
    }
    std::free(shapes_);
    shapes_ = result;
    ++size_;
  }

  void CompositeShape::checkIndex(const size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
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

  Shape& CompositeShape::at(const size_t index)
  {
    checkIndex(index);
    return get(index);
  }

  const Shape& CompositeShape::at(const size_t index) const
  {
    checkIndex(index);
    return get(index);
  }

  Shape& CompositeShape::get(const size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(const size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(const size_t index)
  {
    checkIndex(index);
    delete shapes_[index];
    --size_;
    for (size_t i = index; i < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    if (empty())
    {
      clear();
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    std::free(shapes_);
    size_ = 0;
    shapes_ = nullptr;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  Shape* const* CompositeShape::data() noexcept
  {
    return shapes_;
  }

  const Shape* const* CompositeShape::data() const noexcept
  {
    return shapes_;
  }
}
