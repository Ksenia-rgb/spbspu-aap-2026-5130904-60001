#include "composite-shape.hpp"
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace erin
{
  CompositeShape::CompositeShape() noexcept:
    items_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    CompositeShape()
  {
    if (!other.empty())
    {
      items_ = new Shape *[other.size_];
      while (size_ < other.size_)
      {
        items_[size_] = other.get(size_).clone();
        ++size_;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    CompositeShape()
  {
    swap(other);
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    CompositeShape moved(std::move(other));
    swap(moved);
    return *this;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(items_, other.items_);
    std::swap(size_, other.size_);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (size_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::length_error("Too many shapes");
    }
    std::unique_ptr< Shape *[] > next(new Shape *[size_ + 1]);
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = items_[i];
    }
    next[index] = shape.clone();
    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + 1] = items_[i];
    }
    delete[] items_;
    items_ = next.release();
    ++size_;
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *items_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *items_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
    return get(index);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid shape index");
    }
    return get(index);
  }

  Shape &CompositeShape::first()
  {
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  void CompositeShape::remove(std::size_t index)
  {
    delete &at(index);
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      items_[i - 1] = items_[i];
    }
    --size_;
    items_[size_] = nullptr;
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
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete items_[i];
    }
    delete[] items_;
    items_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}
