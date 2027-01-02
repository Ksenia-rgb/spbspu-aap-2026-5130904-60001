#include "composite-shape.hpp"

#include <cstddef>
#include <utility>

#include <shape.hpp>

size_t degtyarev::CompositeShape::merge(const Shape& shape)
{
  return mergeAt(size_, shape);
}

size_t degtyarev::CompositeShape::merge(const CompositeShape& other)
{
  return mergeAt(size_, other);
}

size_t degtyarev::CompositeShape::merge(CompositeShape&& other)
{
  return mergeAt(size_, std::move(other));
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::merge(const Shape& shape) const
{
  return mergeAt(size_, shape);
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::merge(const CompositeShape& other) const
{
  return mergeAt(size_, other);
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::merge(CompositeShape&& other) const
{
  return mergeAt(size_, std::move(other));
}

size_t degtyarev::CompositeShape::premerge(const Shape& shape)
{
  return mergeAt(0, shape);
}

size_t degtyarev::CompositeShape::premerge(const CompositeShape& other)
{
  return mergeAt(0, other);
}

size_t degtyarev::CompositeShape::premerge(CompositeShape&& other)
{
  return mergeAt(0, std::move(other));
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::premerge(const Shape& shape) const
{
  return mergeAt(0, shape);
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::premerge(const CompositeShape& other) const
{
  return mergeAt(0, other);
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::premerge(CompositeShape&& other) const
{
  return mergeAt(0, std::move(other));
}

size_t degtyarev::CompositeShape::mergeAt(size_t index, const Shape& shape)
{
  checkIndex(index);
  if (find(shape, size_) != size_)
  {
    return 1 + merge();
  }
  add(index, shape);
  return merge();
}

size_t degtyarev::CompositeShape::mergeAt(size_t index, const CompositeShape& other)
{
  checkIndex(index);
  if (this == &other)
  {
    const size_t count = size_;
    return count + merge();
  }
  add(index, other);
  return merge();
}

size_t degtyarev::CompositeShape::mergeAt(size_t index, CompositeShape&& other)
{
  checkIndex(index);
  if (this == &other)
  {
    const size_t count = size_;
    return count + merge();
  }
  add(index, std::move(other));
  return merge();
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::mergeAt(
    size_t index, const Shape& shape) const
{
  checkIndex(index);
  CompositeShape result(*this);
  const size_t pos = find(shape, size_);
  const size_t count = result.mergeAt(index, pos == size_ ? shape : result.get(pos));
  return {std::move(result), count};
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::mergeAt(
    size_t index, const CompositeShape& other) const
{
  checkIndex(index);
  CompositeShape result(*this);
  const size_t count = result.mergeAt(index, this == &other ? result : other);
  return {std::move(result), count};
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::mergeAt(
    size_t index, CompositeShape&& other) const
{
  checkIndex(index);
  CompositeShape result(*this);
  const size_t count = result.mergeAt(index, std::move(this == &other ? result : other));
  return {std::move(result), count};
}

size_t degtyarev::CompositeShape::merge()
{
  size_t count = 0;
  for (size_t i = 0; i < size_; ++i)
  {
    if (find(*shapes_[i], count) == count)
    {
      shapes_[count++] = shapes_[i];
    }
  }
  const size_t removed = size_ - count;
  size_ = count;
  return removed;
}

std::pair< degtyarev::CompositeShape, size_t > degtyarev::CompositeShape::merge() const
{
  CompositeShape result(*this);
  const size_t count = result.merge();
  return {std::move(result), count};
}
