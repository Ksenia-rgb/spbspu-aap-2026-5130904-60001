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

void CompShape::append(const Shape* fig)
{
  this->add(fig, size_);
}

void CompShape::preappend(const Shape* fig)
{
  this->add(fig, 0);
}

void CompShape::add(const Shape* fig, size_t id)
{
  if (id > size) {
    throw std::logic_errod("CompShape::add: id too big");
  }
  if (size + 1 > capacity) {
    //proverka
    this->reserve(capacity*2);
  }

  const Shape* temp = figurs_[id];
  for (size_t i = size_; i > id; i--) {
    figurs_[i] = figurs_[i-1];
  }
  figurs_[id] = fig;
  size_++;
}

const Shape*& CompShape::first()
{
  return this->at(0);
}

const Shape* const& CompShape::first() const
{
  return this->at(0);
}

const Shape*& CompShape::last()
{
  return this->at(size_ - 1);
}

const Shape* const& CompShape::last() const
{
  return this->at(size_-1);
}

const Shape*& CompShape::at(size_t id)
{
  if (id >= size_) {
    throw std::logic_error("CompShape::at: id is too big");
  }
  return figurs_[id];
}

const Shape* const& CompShape::at(size_t id) const
{
  if (id >= size_) {
    throw std::logic_error("CompShape::at: id is too big");
  }
  return figurs_[id];
}


const Shape*& CompShape::get(size_t id)
{
  return figurs_[id];
}

const Shape* const& CompShape::get(size_t id) const
{
  return figurs_[id];
}

void CompShape::remove(size_t id) noexcept
{
  delete figurs[id];
  for (size_t i = id; i < size_-1; i++) {
    figurs[i] = figurs[i+1];
  }
  size--;
}

void CompShape::removeSafety(size_t id)
{
  if (id >= size_) {
    throw std::logic_error("CompShape::remove: id is too big");
  }
  this->remove(id);
}


void CompShape::dropFirst() noexcept
{
  this->remove(0);
}
void CompShape::dropFirstSafety()
{
  this->removeSafety(0);
}
void CompShape::dropLast() noexcept
{
  this->remove(size_-1);
}
void CompShape::dropLastSafety()
{
  this->removeSafety(size_-1);
}

void CompShape::clear() noexcept
{
  for(size_t i = 0; i < size_; i++) {
    delete figurs_[i];
  }
  delete[] figurs;
}


size_t CompShape::size() const noexcept
{
  return size_;
}
size_t CompShape::capacity() const noexcept
{
  return capacity_;
}
bool CompShape::empty() const noexcept
{
  return !size_;
}

void CompShape::reserve(size_t new_cap)
{
  if (new_cap < size_) {
    throw std::logic_error("CompShape::reserve: new_cap is too small");
  }
  const Shape** new_figurs_ = new const Shape*[new_cap];
  for (size_t i = 0; i < size_; i++) {
    new_figurs_[i] = figurs_[i];
  }
  std::swap(new_figurs_, figurs_);
  capacity_ = new_cap;
  delete[] new_figurs_;
}

CompShape CompShape::shrink()
{
  reserve(size_);
}
