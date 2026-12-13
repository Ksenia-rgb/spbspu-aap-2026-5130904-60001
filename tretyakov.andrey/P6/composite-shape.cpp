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
      Shape** temp_shapes = reinterpret_cast< Shape** >(malloc(sizeof(Shape* ) * rhs.size_));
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
      catch(const std::exception& e)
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

  void add(const Shape& shape, size_t pos);
  void preappend(const Shape& shape);
  void append(const Shape& shape);

  Shape& get(size_t pos);
  const Shape& get(size_t pos) const;
  Shape& at(size_t pos);
  const Shape& at(size_t pos) const;

  Shape& first();
  const Shape& first() const;
  Shape& last();
  const Shape& last() const;

  size_t size() const;
  bool empty() const;

  void clear();
  void remove(size_t pos);
  void dropFirst();
  void dropLast();
}