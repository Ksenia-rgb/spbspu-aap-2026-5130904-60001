#include "composite-shape.hpp"

#include <cstdlib>
#include <new>
#include <stdexcept>
#include <utility>

namespace degtyarev
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    Shape** const arr = reinterpret_cast< Shape** >(malloc(other.size_ * sizeof(Shape*)));
    if (arr == nullptr)
    {
      throw std::bad_alloc();
    }
    size_t i = 0;
    try
    {
      for (; i < other.size_; ++i)
      {
        arr[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (size_t j = 0; j < i; ++j)
      {
        delete arr[j];
      }
      free(arr);
      throw;
    }
    shapes_ = arr;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape temp(other);
    std::swap(size_, temp.size_);
    std::swap(shapes_, temp.shapes_);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(shapes_, other.shapes_);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    free(shapes_);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::add(size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    Shape* const temp = shape.clone();
    Shape** const arr = reinterpret_cast< Shape** >(malloc((size_ + 1) * sizeof(Shape*)));
    if (arr == nullptr)
    {
      delete temp;
      throw std::bad_alloc();
    }
    arr[index] = temp;
    for (size_t i = 0; i < index; ++i)
    {
      arr[i] = shapes_[i];
    }
    for (size_t i = index; i < size_; ++i)
    {
      arr[i + 1] = shapes_[i];
    }
    free(shapes_);
    shapes_ = arr;
    ++size_;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  Shape& CompositeShape::first()
  {
    return get(0);
  }

  const Shape& CompositeShape::first() const
  {
    return get(0);
  }

  Shape& CompositeShape::last()
  {
    return get(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return get(size_ - 1);
  }

  Shape& CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index >= size_");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index >= size_");
    }
    return get(index);
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("bad index");
    }

    if (size_ == 1)
    {
      clear();
      return;
    }

    Shape** const arr = reinterpret_cast< Shape** >(malloc((size_ - 1) * sizeof(Shape*)));
    if (arr == nullptr)
    {
      throw std::bad_alloc();
    }

    for (size_t i = 0; i < index; ++i)
    {
      arr[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      arr[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    free(shapes_);
    shapes_ = arr;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    free(shapes_);
    shapes_ = nullptr;
    size_ = 0;
  }
}
