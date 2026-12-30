#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace voronova
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        append(*other.shapes_[i]);
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      std::swap(shapes_, copy.shapes_);
      std::swap(size_, copy.size_);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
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

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::insertClone(const Shape& shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape: invalid insertion index");
    }

    Shape* copy = shape.clone();
    Shape** expanded = nullptr;

    try
    {
      expanded = new Shape*[size_ + 1];
    }
    catch (...)
    {
      delete copy;
      throw;
    }

    for (std::size_t i = 0; i < index; ++i)
    {
      expanded[i] = shapes_[i];
    }

    expanded[index] = copy;

    for (std::size_t i = index; i < size_; ++i)
    {
      expanded[i + 1] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = expanded;
    ++size_;
  }

  void CompositeShape::append(const Shape& shape)
  {
    insertClone(shape, size_);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    insertClone(shape, 0);
  }

  void CompositeShape::add(const Shape& shape, std::size_t index)
  {
    insertClone(shape, index);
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
    if (empty())
    {
      throw std::out_of_range("CompositeShape: empty container");
    }
    return shapes_[size_ - 1][0];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape: empty container");
    }
    return shapes_[size_ - 1][0];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: invalid index");
    }

    if (size_ == 1)
    {
      delete shapes_[0];
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = 0;
      return;
    }

    Shape** reduced = new Shape*[size_ - 1];

    for (std::size_t i = 0; i < index; ++i)
    {
      reduced[i] = shapes_[i];
    }

    for (std::size_t i = index + 1; i < size_; ++i)
    {
      reduced[i - 1] = shapes_[i];
    }

    delete shapes_[index];
    delete[] shapes_;
    shapes_ = reduced;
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
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    delete[] shapes_;
    shapes_ = nullptr;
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
