#include "comp-shape.hpp"
#include <limits>
#include <stdexcept>
#include <utility>

namespace zahovaev {
  CompShape::CompShape():
    figurs_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompShape::CompShape(const CompShape& rhs):
    figurs_(new Shape*[rhs.capacity_]),
    size_(0),
    capacity_(rhs.capacity_)
  {
    try {
      for (; size_ < rhs.size_; size_++) {
        figurs_[size_] = rhs.figurs_[size_]->clone();
      }
    } catch (...) {
      this->clear();
    }
  }
  CompShape::CompShape(CompShape&& rhs) noexcept:
    figurs_(rhs.figurs_),
    size_(rhs.size_),
    capacity_(rhs.capacity_)
  {
    rhs.figurs_ = nullptr;
    rhs.size_ = 0;
    rhs.capacity_ = 0;
  }

  CompShape& CompShape::operator=(const CompShape& rhs)
  {
    CompShape res(rhs);
    std::swap(*this, res);
    return *this;
  }
  CompShape& CompShape::operator=(CompShape&& rhs) noexcept
  {
    std::swap(*this, rhs);
    return *this;
  }

  CompShape::~CompShape() noexcept
  {
    this->clear();
  }

  void CompShape::append(Shape* fig)
  {
    this->add(fig, size_);
  }

  void CompShape::preappend(Shape* fig)
  {
    this->add(fig, 0);
  }

  void CompShape::add(Shape* fig, size_t id)
  {
    if (id > size_) {
      throw std::logic_error("CompShape::add(const Shape*, size_t): id too big");
    }
    if (size_ == capacity_) {
      if (capacity_ > std::numeric_limits< size_t >::max() / 2) {
        throw std::logic_error("CompShape::add(const Shape*, size_t): Overflow");
      }
      this->reserve(capacity_ * 2 + !capacity_);
    }

    for (size_t i = size_; i > id; i--) {
      figurs_[i] = figurs_[i - 1];
    }
    figurs_[id] = fig;
    size_++;
  }

  Shape*& CompShape::first()
  {
    return this->at(0);
  }

  Shape* const& CompShape::first() const
  {
    return this->at(0);
  }

  Shape*& CompShape::last()
  {
    return this->at(size_ - 1);
  }

  Shape* const& CompShape::last() const
  {
    return this->at(size_ - 1);
  }

  Shape*& CompShape::at(size_t id)
  {
    if (id >= size_) {
      throw std::logic_error("CompShape::at: id is too big");
    }
    return figurs_[id];
  }

  Shape* const& CompShape::at(size_t id) const
  {
    if (id >= size_) {
      throw std::logic_error("CompShape::at: id is too big");
    }
    return figurs_[id];
  }

  Shape*& CompShape::get(size_t id) noexcept
  {
    return figurs_[id];
  }

  Shape* const& CompShape::get(size_t id) const noexcept
  {
    return figurs_[id];
  }

  void CompShape::remove(size_t id) noexcept
  {
    delete figurs_[id];
    for (size_t i = id; i < size_ - 1; i++) {
      figurs_[i] = figurs_[i + 1];
    }
    size_--;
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
    this->remove(size_ - 1);
  }
  void CompShape::dropLastSafety()
  {
    this->removeSafety(size_ - 1);
  }

  void CompShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++) {
      delete figurs_[i];
    }
    delete[] figurs_;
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
    Shape** new_figurs_ = new Shape*[new_cap];
    for (size_t i = 0; i < size_; i++) {
      new_figurs_[i] = figurs_[i];
    }
    std::swap(new_figurs_, figurs_);
    capacity_ = new_cap;
    delete[] new_figurs_;
  }

  void CompShape::shrink()
  {
    reserve(size_);
  }

  size_t CompShape::getSize() const
  {
    return size_;
  }
}
