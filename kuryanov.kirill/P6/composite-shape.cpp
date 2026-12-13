#include "composite-shape.hpp"
#include <cstdlib>
#include <new>
#include <stdexcept>
#include <utility>
#include <stddef.h>
#include "../common/shape.hpp"

kuryanov::CompositeShape::~CompositeShape()
{
  clear();
}

kuryanov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

kuryanov::CompositeShape::CompositeShape(const CompositeShape& rhs):
  CompositeShape()
{
  for (size_t i = 0; i < rhs.size(); ++i)
  {
    append(rhs.get(i));
  }
}

kuryanov::CompositeShape::CompositeShape(CompositeShape&& rhs) noexcept:
  shapes_(rhs.shapes_),
  size_(rhs.size_)
{
  rhs.shapes_ = nullptr;
  rhs.size_ = 0;
}

kuryanov::CompositeShape& kuryanov::CompositeShape::operator=(const CompositeShape& rhs)
{
  if (this != &rhs)
  {
    CompositeShape copy(rhs);
    *this = std::move(copy);
  }
  return *this;
}

kuryanov::CompositeShape& kuryanov::CompositeShape::operator=(CompositeShape&& rhs) noexcept
{
  if (this != &rhs)
  {
    clear();
    shapes_ = rhs.shapes_;
    size_ = rhs.size_;
    rhs.shapes_ = nullptr;
    rhs.size_ = 0;
  }
  return *this;
}

void kuryanov::CompositeShape::preappend(const Shape& shp)
{
  add(shp, 0);
}

void kuryanov::CompositeShape::append(const Shape& shp)
{
  add(shp, size_);
}

void kuryanov::CompositeShape::add(const Shape& shp, size_t id)
{
  if (id > size_)
  {
    throw std::out_of_range("Invalid index");
  }
  Shape* const copy = shp.clone();
  Shape** const temp = static_cast< Shape** >(std::malloc((size_ + 1) * sizeof(Shape*)));
  if (temp == nullptr)
  {
    delete copy;
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < id; ++i)
  {
    temp[i] = shapes_[i];
  }
  temp[id] = copy;
  for (size_t i = id; i < size_; ++i)
  {
    temp[i + 1] = shapes_[i];
  }
  std::free(shapes_);
  shapes_ = temp;
  ++size_;
}

kuryanov::Shape& kuryanov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const kuryanov::Shape& kuryanov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

kuryanov::Shape& kuryanov::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

const kuryanov::Shape& kuryanov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[0];
}

const kuryanov::Shape& kuryanov::CompositeShape::at(size_t id) const
{
  if (id >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[id];
}

kuryanov::Shape& kuryanov::CompositeShape::at(size_t id)
{
  if (id >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[id];
}

const kuryanov::Shape& kuryanov::CompositeShape::get(size_t id) const noexcept
{
  return *shapes_[id];
}

kuryanov::Shape& kuryanov::CompositeShape::get(size_t id) noexcept
{
  return *shapes_[id];
}

void kuryanov::CompositeShape::remove(size_t id)
{
  if (id >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  delete (shapes_[id]);
  for (size_t i = id; i < size_ - 1; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  shapes_[size_] = nullptr;
}

void kuryanov::CompositeShape::dropFirst()
{
  remove(0);
}

void kuryanov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void kuryanov::CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete (shapes_[i]);
  }
  std::free(shapes_);
  shapes_ = nullptr;
  size_ = 0;
}

size_t kuryanov::CompositeShape::size() const
{
  return size_;
}

bool kuryanov::CompositeShape::empty() const
{
  return size() == 0;
}
