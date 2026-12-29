#include "words.hpp"
#include <stdexcept>
#include <limits>

namespace zahovaev {
  Words::Words():
    con_el_(0),
    size_(0),
    the_words_(nullptr)
  {}

  Words::Words(size_t size, char field):
    con_el_(size),
    size_(size),
    the_words_(new char[size])
  {
    for (size_t i = 0; i < size; i++) {
      the_words_[i] = field;
    }
  }

  Words::Words(const Words& rhs):
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_words_(new char[rhs.size_])
  {
    for (size_t i = 0; i < con_el_; i++) {
      the_words_[i] = rhs.the_words_[i];
    }
  }

  Words::Words(const char* rhs, size_t size):
    con_el_(size),
    size_(size),
    the_words_(new char[size])
  {
    for (size_t i = 0; i < size; i++) {
      the_words_[i] = rhs[i];
    }
  }

  Words& Words::operator=(Words&& rhs) noexcept
  {
    std::swap(the_words_, rhs.the_words_);
    std::swap(size_, rhs.size_);
    std::swap(con_el_, rhs.con_el_);
    return *this;
  }

  Words& Words::operator=(const Words& rhs)
  {
    Words res(rhs);
    std::swap(the_words_, res.the_words_);
    std::swap(size_, res.size_);
    std::swap(con_el_, res.con_el_);
    return *this;
  }

  Words::~Words()
  {
    delete[] the_words_;
  }

  Words Words::expand()
  {
    if (size_ > std::numeric_limits< size_t >::max() / 2) {
      throw std::logic_error("Words::expand: Overflow");
    }
    Words res(size_ * 2 + (size_ == 0), '0');
    for (size_t i = 0; i < con_el_; i++) {
      res.the_words_[i] = the_words_[i];
    }
    std::swap(the_words_, res.the_words_);
    std::swap(size_, res.size_);
    return *this;
  }

  Words Words::add(char el)
  {
    Words res(*this);
    if (con_el_ >= size_) {
      res = res.expand();
    }
    res.the_words_[con_el_++] = el;
    std::swap(the_words_, res.the_words_);
    std::swap(size_, res.size_);
    return *this;
  }

  size_t Words::getSize() const
  {
    return size_;
  }

  size_t Words::getCon() const
  {
    return con_el_;
  }

  char Words::getChar(const size_t i) const noexcept
  {
    return the_words_[i];
  }

  char* Words::getStr() const
  {
    return the_words_;
  }
}

