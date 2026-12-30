#include "word.hpp"
#include <stdexcept>
#include <new>
#include <cstdlib>
#include <limits>

namespace zahovaev {
  char* allocateChar(size_t n)
  {
    if (!n) {
      return nullptr;
    }

    char* const ptr = static_cast< char* >(std::malloc(n * sizeof(char)));
    if (!ptr) {
      throw std::bad_alloc();
    }
    return ptr;
  }

  size_t newNonLinearSize(size_t size)
  {
    const size_t max_size_t = std::numeric_limits< size_t >::max();
    const size_t four = 4, five = 5;
    if (!size) {
      return 1;
    } else if (size < max_size_t / 2) {
      return size * 2;
    } else if (size / 2 < max_size_t / 3) {
      return size / 2 * 3;
    } else if (size / four < max_size_t / five) {
      return size / four * five;
    } else if (size < max_size_t) {
      return size + 1;
    }
    throw std::logic_error("newNonLinearSize(size_t): Overflow");
  }

  Word::Word():
    con_el_(0),
    size_(0),
    the_word_(nullptr)
  {}

  Word::Word(size_t size, char field):
    con_el_(size),
    size_(size),
    the_word_(allocateChar(size))
  {
    for (size_t i = 0; i < size; i++) {
      the_word_[i] = field;
    }
  }

  Word::Word(const Word& rhs):
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_word_(allocateChar(rhs.size_))
  {
    for (size_t i = 0; i < con_el_; i++) {
      the_word_[i] = rhs.the_word_[i];
    }
  }

  Word::Word(Word&& rhs) noexcept:
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_word_(rhs.the_word_)
  {
    rhs.con_el_ = 0;
    rhs.size_ = 0;
    rhs.the_word_ = nullptr;
  }

  Word::Word(const char* begin, size_t size):
    con_el_(size),
    size_(size),
    the_word_(allocateChar(size))
  {
    size_t j = 0;
    for (const char* i = begin; i < begin + size; i++) {
      the_word_[j++] = *i;
    }
  }

  Word& Word::operator=(Word&& rhs) noexcept
  {
    std::swap(the_word_, rhs.the_word_);
    std::swap(size_, rhs.size_);
    std::swap(con_el_, rhs.con_el_);
    return *this;
  }

  Word& Word::operator=(const Word& rhs)
  {
    Word res(rhs);
    std::swap(the_word_, res.the_word_);
    std::swap(size_, res.size_);
    std::swap(con_el_, res.con_el_);
    return *this;
  }

  Word::~Word()
  {
    std::free(the_word_);
  }

  Word Word::expand() const
  {
    try {
      Word res(newNonLinearSize(size_), '0');
      for (size_t i = 0; i < con_el_; i++) {
        res.the_word_[i] = the_word_[i];
      }
      res.con_el_ = con_el_;
      return res;
    } catch (const std::logic_error& e) {
      throw std::logic_error("Word::expand(): Overflow");
    }
  }

  void Word::add(char el)
  {
    this->add(el, con_el_);
  }

  void Word::add(char el, size_t i)
  {
    if (i > con_el_) {
      throw std::logic_error("Word::add(char, size_t): i is too big");
    }
    Word res(*this);
    if (con_el_ >= size_) {
      res = res.expand();
    }
    for (size_t o = res.con_el_; o > i; o--) {
      res.the_word_[o] = res.the_word_[o - 1];
    }
    res.the_word_[i] = el;
    std::swap(the_word_, res.the_word_);
    std::swap(size_, res.size_);
    con_el_++;
  }

  void Word::rem() noexcept
  {
    this->rem(con_el_ - 1);
  }

  void Word::rem(size_t i) noexcept
  {
    for (size_t o = i; o < con_el_ - 1; o++) {
      the_word_[o] = the_word_[o + 1];
    }
    con_el_--;
  }

  size_t Word::getSize() const
  {
    return size_;
  }

  size_t Word::getCon() const
  {
    return con_el_;
  }

  char Word::getChar(const size_t i) const noexcept
  {
    return the_word_[i];
  }

  char* Word::getStr() const
  {
    return the_word_;
  }
}

