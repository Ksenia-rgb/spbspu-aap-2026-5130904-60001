#include "composite-shape.hpp"

parshina::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

parshina::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ != 0)
  {
    shapes_ = new Shape *[other.size_];
    try
    {
      for (size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }
}

parshina::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

parshina::CompositeShape::~CompositeShape()
{
  clear();
}

parshina::CompositeShape & parshina::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    clear();
    shapes_ = copy.shapes_;
    size_ = copy.size_;
    copy.shapes_ = nullptr;
    copy.size_ = 0;
  }
  return *this;
}

parshina::CompositeShape & parshina::CompositeShape::operator=(CompositeShape && other) noexcept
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

void parshina::CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete [] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t parshina::CompositeShape::size() const
{
  return size_;
}

bool parshina::CompositeShape::empty() const
{
  return size_ == 0;
}
