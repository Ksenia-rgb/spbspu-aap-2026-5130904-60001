#include <cstdlib>
#include <stdexcept>
#include <utility>
#include "composite-shape.hpp"

namespace tretyakov
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}
  CompositeShape::CompositeShape(const CompositeShape& rhs):
    shapes_(nullptr),
    size_(0)
  {
    if (rhs.size_ != 0)
    {
      Shape** const temp_shapes = reinterpret_cast< Shape** >(malloc(sizeof(Shape*) * rhs.size_));
      if (temp_shapes == nullptr)
      {
        throw std::bad_alloc();
      }
      try
      {
        for (size_t i = 0; i < rhs.size_; ++i)
        {
          temp_shapes[i] = rhs.shapes_[i]->clone();
        }
      }
      catch (const std::exception& e)
      {
        for (size_t i = 0; i < rhs.size_; ++i)
        {
          delete temp_shapes[i];
        }
        free(temp_shapes);
        throw e.what();
      }
      shapes_ = temp_shapes;
      size_ = rhs.size_;
    }
  }
  CompositeShape::CompositeShape(CompositeShape&& rhs) noexcept:
    shapes_(rhs.shapes_),
    size_(rhs.size_)
  {
    rhs.shapes_ = nullptr;
    rhs.size_ = 0;
  }
  CompositeShape& CompositeShape::operator=(const CompositeShape& rhs)
  {
    if (this != &rhs)
    {
      CompositeShape tmp(rhs);
      std::swap(shapes_, tmp.shapes_);
      std::swap(size_, tmp.size_);
    }
    return *this;
  }
  CompositeShape& CompositeShape::operator=(CompositeShape&& rhs) noexcept
  {
    if (this != &rhs)
    {
      std::swap(shapes_, rhs.shapes_);
      std::swap(size_, rhs.size_);
    }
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

  void CompositeShape::add(const Shape& shape, size_t pos)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Incorrect position: from 0 to size of array");
    }
    Shape** const temp_shapes = reinterpret_cast< Shape** >(malloc(sizeof(Shape*) * (size_ + 1)));
    if (temp_shapes == nullptr)
    {
      throw std::bad_alloc();
    }
    for (size_t i = 0; i < pos; ++i)
    {
      temp_shapes[i] = shapes_[i];
    }
    temp_shapes[pos] = shape.clone();
    for (size_t i = pos; i < size_; ++i)
    {
      temp_shapes[i + 1] = shapes_[i];
    }
    free(shapes_);
    shapes_ = temp_shapes;
    ++size_;
  }
  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }
  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  Shape& CompositeShape::get(size_t pos)
  {
    return *(shapes_[pos]);
  }
  const Shape& CompositeShape::get(size_t pos) const
  {
    return *(shapes_[pos]);
  }
  Shape& CompositeShape::at(size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Incorrect position: from 0 to (size of array - 1)");
    }
    return get(pos);
  }
  const Shape& CompositeShape::at(size_t pos) const
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Incorrect position: from 0 to (size of array - 1)");
    }
    return get(pos);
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

  size_t CompositeShape::size() const
  {
    return size_;
  }
  bool CompositeShape::empty() const
  {
    return size_ == 0;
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
  void CompositeShape::remove(size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Incorrect position: from 0 to (size of array - 1)");
    }
    if (size_ == 1)
    {
      clear();
      return;
    }
    Shape** const temp_shapes = reinterpret_cast< Shape** >(malloc(sizeof(Shape*) * (size_ - 1)));
    if (temp_shapes == nullptr)
    {
      throw std::bad_alloc();
    }
    for (size_t i = 0; i < pos; ++i)
    {
      temp_shapes[i] = shapes_[i];
    }
    for (size_t i = pos; i < size_ - 1; ++i)
    {
      temp_shapes[i] = shapes_[i + 1];
    }
    delete shapes_[pos];
    free(shapes_);
    shapes_ = temp_shapes;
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
}
