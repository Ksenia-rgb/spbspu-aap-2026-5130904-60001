#include "words.hpp"
#include <cstddef>
#include <stdexcept>
#include <limits>

namespace zahovaev {
  Words::Words():
    con_el_(0),
    size_(0),
    the_words_(nullptr)
  {}

  Words::Words(size_t size):
    con_el_(size),
    size_(size),
    the_words_(new Word[size])
  {}

  Words::Words(const Words& rhs):
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_words_(new Word[size_])
  {
    for (size_t i = 0; i < con_el_; i++) {
      the_words_[i] = rhs.the_words_[i];
    }
  }

  Words::Words(Words&& rhs) noexcept:
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_words_(rhs.the_words_)
  {
    rhs.con_el_ = 0;
    rhs.size_ = 0;
    rhs.the_words_ = nullptr;
  }

  Words::~Words()
  {
    delete[] the_words_;
  }

  Words& Words::operator=(Words&& rhs) noexcept
  {
    std::swap(con_el_, rhs.con_el_);
    std::swap(size_, rhs.size_);
    std::swap(the_words_, rhs.the_words_);
    return *this;
  }

  Words& Words::operator=(const Words& rhs)
  {
    if (rhs.the_words_ == the_words_) {
      return *this;
    }
    Words res(rhs);
    std::swap(con_el_, res.con_el_);
    std::swap(size_, res.size_);
    std::swap(the_words_, res.the_words_);
    return *this;
  }

  size_t Words::getCon() const
  {
    return con_el_;
  }
  size_t Words::getSize() const
  {
    return size_;
  }
  Word* Words::getWords() const
  {
    return the_words_;
  }

  void Words::add(const Word& el)
  {
    Words res;
    if (con_el_ == size_) {
      if (size_ == std::numeric_limits< size_t >::max()) {
        throw std::logic_error("Words::add(const Word&): Overflow");
      }
      res = Words(++size_);
      for (size_t i = 0; i < con_el_; i++) {
        res.the_words_[i] = the_words_[i];
      }
    }
    res.the_words_[con_el_++] = el;
    std::swap(the_words_, res.the_words_);
  }

  void Words::rem() noexcept
  {
    con_el_--;
  }
}
