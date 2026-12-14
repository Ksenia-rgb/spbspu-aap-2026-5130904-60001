#include "comp-shape.hpp"

CompShape::CompShape():
  figurs_(nullptr),
  size_(0),
  capacity_(0)
{}


CompShape::CompShape(const CompShape& rhs):
  figurs_(new Shape*[rhs.capacity_]),
  size_(0),
  capacity(rhs.capacity_)
{
  try {
    for (; size_ < rhs.size_;size_++) {
      figurs_[size_] = rhs[size_].clone();
    }
  } catch (...) {
    this->clear();
  }
}
CompShape::CompShape(CompShape&& rhs) noexcept:
  figurs(rhs.figurs_),
  size_(rhs.size_),
  capacity(rhs.capacity)
{
  rhs.figurs_ = nullptr;
  rhs.size_ = 0;
  rhs.capacity = 0;
}
CompShape::CompShape& operator=(const CompShape& rhs)
{
  CompShape res(rhs);
  std::swap(*this, res);
  return *this;
}
CompShape::CompShape& operator=(CompShape&& rhs) noexcept
{
  std::swap(*this, rhs);
  return *this;
}

CompShape::~CompShape() noexcept
{
  this->clear();
}

