#include "words.hpp"
#include <stdexcept>
#include <limits>

namespace zahovaev {
  size_t newNonLinearSize(size_t size)
  {
    size_t max_size_t = std::numeric_limits<size_t>::max();
    if (size < max_size_t / 2) {
      return size * 2;
    } else if (size / 2 < max_size_t / 3) {
      return size * 3 / 2;
    } else if (size / 4 < max_size_t / 5) {
      return size * 5 / 4;
    } else if (size < max_size_t) {
      return size + 1;
    }
    throw std::logic_error("newNonLinearSize(size_t): Overflow");
  }

  Word::Word():
    con_el_(1),
    size_(1),
    the_word_(new char[1])
  {
    the_word_[0] = '\0';
  }

  Word::Word(size_t size, char field):
    con_el_(size+1),
    size_(size+1),
    the_word_(new char[size+1])
  {
    for (size_t i = 0; i < size; i++) {
      the_word_[i] = field;
    }
    the_word_[size] = '\0';
  }

  Word::Word(const Word& rhs):
    con_el_(rhs.con_el_),
    size_(rhs.size_),
    the_word_(new char[rhs.size_])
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
    delete[] rhs.the_word_;
  }

  Word::Word(const char* begin, size_t size):
    con_el_(size+1),
    size_(size+1),
    the_word_(new char[size])
  {
    size_t j = 0;
    for (const char* i = begin; i < begin + size; i++) {
        the_word_[j++] = *i;
    }
    the_word_[j] = '\0';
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
    delete[] the_word_;
  }

  Word Word::expand()
  {
    try {
      Word res(newNonLinearSize(size_), '0');
      for (size_t i = 0; i < con_el_; i++) {
        res.the_word_[i] = the_word_[i];
      }
      std::swap(the_word_, res.the_word_);
      std::swap(size_, res.size_);
      return *this;
    } catch (...) {
      throw std::logic_error("Words::expand(): Overflow");
    }
  }
  
  Word Word::add(char el)
  {
    return this->add(el, con_el_);
  }

  Word Word::add(char el, size_t i)
  {
    if (i - 1 > con_el_) {
      throw std::logic_error("Words::add(char, size_t): i is too big");
    }
    Word res(*this);
    if (con_el_ >= size_) {
      res = res.expand();
    }
    for (size_t o = res.con_el_; o > i; o--) {
      res.the_word_[o] = res.the_word_[o-1];
    }
    res.the_word_[i] = el;
    std::swap(the_word_, res.the_word_);
    std::swap(size_, res.size_);
    con_el_++;
    return *this;
  }

  Word Word::rem() noexcept
  {
    return this->rem(con_el_ - 1);
  }

  Word Word::rem(size_t i) noexcept
  {
    for (size_t o = i; o < con_el_ - 1; o++) {
      the_word_[o] = the_word_[o+1];
    }
    con_el_--;
    return *this;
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

