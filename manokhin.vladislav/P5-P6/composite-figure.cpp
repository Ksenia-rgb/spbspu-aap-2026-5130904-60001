#include "composite-figure.hpp"

namespace manokhin {
  CompositeFigure::CompositeFigure():
    size_(0), data_(nullptr)
  {}

  CompositeFigure::CompositeFigure(size_t size):
  size_(size), data_(new Shape * [size])
  {}

  CompositeFigure::CompositeFigure(size_t size, Shape ** data):
  size_(size), data_(data)
  {}

  CompositeFigure::~CompositeFigure() {
    for (size_t i = 0; i < size_; i++) {
      delete data_[i];
    }
    delete[] data_;
  }

  void CompositeFigure::clear() {
    for (size_t i = 0; i < size_; i++) {
      delete data_[i];
    }
    delete [] data_;
    size_ = 0;
  }

  CompositeFigure::CompositeFigure(const CompositeFigure & rhs) {
    data_ = new Shape * [rhs.size_];
    size_ = 0;
    try {
      for (size_t i = 0; i < rhs.size_; i++) {
        data_[size_++] = rhs.data_[i]->clone();
      }
    } catch (const std::bad_alloc &) {
      clear();
      throw;
    }
  }

  CompositeFigure & CompositeFigure::operator=(const CompositeFigure & rhs) {
    if (this != &rhs) {
      CompositeFigure temp(rhs);
      std::swap(data_, temp.data_);
      std::swap(size_, temp.size_);
      return *this;
    }

    return *this;
  }

  CompositeFigure::CompositeFigure(CompositeFigure && rhs) noexcept {
    if (&rhs != this) {
      clear();
      data_ = nullptr;

      std::swap(data_, rhs.data_);
      std::swap(size_, rhs.size_);
    }
  }

  CompositeFigure & CompositeFigure::operator=(CompositeFigure && rhs) noexcept {
    CompositeFigure temp(std::move(rhs));
    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    return *this;
  }

  void CompositeFigure::add(Shape * shp, const size_t pos) {
    Shape ** temp = new Shape * [size_+1];
    size_t p = 0;
    for (size_t i = 0; i < size_+1; i++) {
      if (i == pos) {
        temp[i] = shp;
        continue;
      }
      temp[i] = data_[p++];
    }
    data_ = temp;
  }

  void CompositeFigure::preappend(Shape * shp) {
    this->add(shp, 0);
  }

  void CompositeFigure::append(Shape * shp) {
    this->add(shp, size_);
  }

  Shape & CompositeFigure::at(const size_t pos) {
    if (pos >= size_) throw std::out_of_range("Out of range");

    return *data_[pos];
  }

  Shape const & CompositeFigure::at(const size_t pos) const {
    if (pos >= size_) throw std::out_of_range("Out of range");

    return *data_[pos];
  }

  Shape & CompositeFigure::get(const size_t pos) noexcept {
    return *data_[pos];
  }

  Shape const & CompositeFigure::get(const size_t pos) const noexcept {
    return *data_[pos];
  }

  Shape & CompositeFigure::last() {
    return at(size_-1);
  }

  Shape const & CompositeFigure::last() const {
    return at(size_-1);
  }

  Shape & CompositeFigure::first() {
    return at(0);
  }

  Shape const & CompositeFigure::first() const {
    return at(0);
  }

  void CompositeFigure::remove(const size_t pos) noexcept {
    Shape ** temp = new Shape * [size_-1];
    const size_t tmp_size = size_-1;
    size_t p = 0;
    for (size_t i = 0; i < size_; i++) {
      if (i == pos) continue;
      temp[p++] = data_[i];
    }
    clear();
    data_ = temp;
    size_ = tmp_size;
  }

  void CompositeFigure::dropFirst() noexcept {
    remove(0);
  }

  void CompositeFigure::dropLast() noexcept {
    remove(size_-1);
  }

  size_t CompositeFigure::size() const noexcept {
    return size_;
  }

  Shape ** CompositeFigure::data() const noexcept {
    return data_;
  }

  bool CompositeFigure::empty() const noexcept {
    return size_ == 0;
  }
}
