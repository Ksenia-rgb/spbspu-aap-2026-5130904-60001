#include "composite-shape.hpp"

parshina::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

parshina::CompositeShape::~CompositeShape()
{
  clear();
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
