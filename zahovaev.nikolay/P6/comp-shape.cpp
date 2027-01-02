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
      throw;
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

  void CompShape::append(const CompShape& fig)
  {
    this->add(fig, size_);
  }

  void CompShape::append(CompShape&& fig)
  {
    this->add(fig, size_);
  }
  CompShape* CompShape::append(Shape* fig) const
  {
    return this->add(fig, size_);
  }
  CompShape* CompShape::append(const CompShape& fig) const
  {
    return this->add(fig, size_);
  }
  CompShape* CompShape::append(CompShape&& fig) const
  {
    return this->add(fig, size_);
  }

  void CompShape::preappend(Shape* fig)
  {
    this->add(fig, 0);
  }
  void CompShape::preappend(const CompShape& fig)
  {
    this->add(fig, 0);
  }
  void CompShape::preappend(CompShape&& fig)
  {
    this->add(fig, 0);
  }
  CompShape* CompShape::preappend(Shape* fig) const
  {
    return this->add(fig, 0);
  }
  CompShape* CompShape::preappend(const CompShape& fig) const
  {
    return this->add(fig, 0);
  }
  CompShape* CompShape::preappend(CompShape&& fig) const
  {
    return this->add(fig, 0);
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

  void CompShape::add(const CompShape& fig, size_t id)
  {
    if (id > size_) {
      throw std::logic_error("CompShape::add(cosnt CompShape&, size_t): id too big");
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::add(const CompShape&, size_t): Overflow");
    }
    this->add(std::move(CompShape(fig)), id);
  }

  void CompShape::add(CompShape&& fig, size_t id)
  {
    if (fig.figurs_ == figurs_ || fig.empty()) {
      return;
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::add(CompShape&&, size_t): Overflow");
    }
    if (id > size_) {
      throw std::logic_error("CompShape::add(CompShape&&, size_t): id too big");
    }
    if (size_ + fig.size_ >= capacity_) {
      if (capacity_ > std::numeric_limits< size_t >::max() / 2) {
        throw std::logic_error("CompShape::add(const Shape*, size_t): Overflow");
      }
      this->reserve(size_ + fig.size_);
    } 
    for (size_t i = size_ ; i > id; i--) {
      figurs_[i + fig.size_ - 1] = figurs_[i - 1];
    }
    for (size_t i = id; i < id + fig.size_; i++) {
      figurs_[i] = fig.figurs_[i - id];
    }
    size_ += fig.size_;
    fig.figurs_ = nullptr;
    fig.size_ = 0;
    fig.capacity_ = 0;
  }

  CompShape* CompShape::add(Shape* fig, size_t id) const
  {
    if (id > size_) {
      throw std::logic_error("CompShape::add(Shape*, size_t): id too big");
    }
    CompShape* a = new CompShape(*this);
    a->add(fig, id);
    return a;
  }
  CompShape* CompShape::add(const CompShape& fig, size_t id) const
  {
    if (id > size_) {
      throw std::logic_error("CompShape::add(Shape*, size_t): id too big");
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::add(const CompShape&, size_t): Overflow");
    }
    CompShape* a = new CompShape(*this);
    a->add(fig, id);
    return a;
  }
  CompShape* CompShape::add(CompShape&& fig, size_t id) const
  {
    if (id > size_) {
      throw std::logic_error("CompShape::add(Shape*, size_t): id too big");
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::add(CompShape&&, size_t): Overflow");
    }
    CompShape* a = new CompShape(*this);
    a->add(fig, id);
    return a;
  }

  size_t CompShape::merge(Shape* fig)
  {
    return this->mergeAt(fig, size_);
  }
  size_t CompShape::merge(const CompShape& fig)
  {
    return this->mergeAt(fig, size_);
  }
  size_t CompShape::merge(CompShape&& fig)
  {
    return this->mergeAt(fig, size_);
  }
  size_t CompShape::merge()
  {
    return this->mergeAt();
  }
  CompShape* CompShape::merge(Shape* fig) const
  {
    return this->mergeAt(fig, size_);
  }
  CompShape* CompShape::merge(const CompShape& fig) const
  {
    return this->mergeAt(fig, size_);
  }
  CompShape* CompShape::merge(CompShape&& fig) const
  {
    return this->mergeAt(fig, size_);
  }
  CompShape* CompShape::merge() const
  {
    return this->mergeAt();
  }

  size_t CompShape::premerge(Shape* fig)
  {
    return this->mergeAt(fig, 0);
  }
  size_t CompShape::premerge(const CompShape& fig)
  {
    return this->mergeAt(fig, 0);
  }
  size_t CompShape::premerge(CompShape&& fig)
  {
    return this->mergeAt(fig, 0);
  }
  size_t CompShape::premerge()
  {
    return this->mergeAt();
  }
  CompShape* CompShape::premerge(Shape* fig) const
  {
    return this->mergeAt(fig, 0);
  }
  CompShape* CompShape::premerge(const CompShape& fig) const
  {
    return this->mergeAt(fig, 0);
  }
  CompShape* CompShape::premerge(CompShape&& fig) const
  {
    return this->mergeAt(fig, 0);
  }
  CompShape* CompShape::premerge() const
  {
    return this->mergeAt();
  }

  size_t CompShape::mergeAt(Shape* fig, size_t id)
  {
    if (id > size_) {
      throw std::logic_error("CompShape::mergeAt(Shape*, size_t): id too big");
    }
    for (size_t i = 0; i < size_; i++) {
      if (fig == figurs_[i]) {
        return 1;
      }
    }
    this->add(fig, id);
    return 0;
  }
  size_t CompShape::mergeAt(const CompShape& fig, size_t id)
  {
    if (id > size_) {
      throw std::logic_error("CompShape::mergeAt(cosnt CompShape&, size_t): id too big");
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::mergeAt(const CompShape&, size_t): Overflow");
    }
    return this->mergeAt(std::move(CompShape(fig)), id);
  }
  size_t CompShape::mergeAt(CompShape&& fig, size_t id)
  {
    if (id > size_) {
      throw std::logic_error("CompShape::mergeAt(CompShape&&, size_t): id too big");
    }
    if (size_ > std::numeric_limits<size_t>::max() - fig.size_) {
      throw std::logic_error("CompShape::mergeAt(CompShape&&, size_t): Overflow");
    }
    size_t cnt = fig.mergeAt();
    this->add(fig, id);
    return cnt;
  }
  size_t CompShape::mergeAt()
  {
    return this->uniqFrom(*this);
  }
  CompShape* CompShape::mergeAt(Shape* fig, size_t id) const
  {
    CompShape* a = new CompShape(*this);
    a->mergeAt(fig, id);
    return a;
  }
  CompShape* CompShape::mergeAt(const CompShape& fig, size_t id) const
  {
    return this->mergeAt(std::move(CompShape(fig)), id);
  }
  CompShape* CompShape::mergeAt(CompShape&& fig, size_t id) const
  {
    CompShape* a = new CompShape(*this);
    a->mergeAt(fig, id);
    return a;
  }
  CompShape* CompShape::mergeAt() const
  {
    CompShape* a = new CompShape(*this);
    a->mergeAt();
    return a;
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
    Shape** new_figurs = new Shape*[new_cap];
    for (size_t i = 0; i < size_; i++) {
      new_figurs[i] = figurs_[i];
    }
    std::swap(new_figurs, figurs_);
    capacity_ = new_cap;
    delete[] new_figurs;
  }

  void CompShape::shrink()
  {
    reserve(size_);
  }

  void CompShape::notRemove(size_t id) noexcept
  {
    for (size_t i = id; i < size_ - 1; i++) {
      figurs_[i] = figurs_[i + 1];
    }
    size_--;
  }

  size_t CompShape::uniqFrom(CompShape& fig) noexcept
  {
    size_t cnt = 0;
    for (size_t i = 0; i < fig.size_;) {
      bool is_uniq = true;
      for (size_t j = 0; j < size_; j++) {
        if (fig.figurs_[i] == figurs_[j]) {
          cnt++;
          is_uniq = false;
          fig.notRemove(i);
          break;
        }
      }
      i += is_uniq;
    }
    return cnt;
  }
}
