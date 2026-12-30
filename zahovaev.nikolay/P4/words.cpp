#include "words.hpp"
#include "word.hpp"
#include <cstddef>
#include <new>
#include <stdexcept>
#include <limits>

namespace zahovaev {
  Word* allocateWord(size_t n)
  {
    if (!n) {
      return nullptr;
    }

    Word* const ptr = static_cast< Word* >(std::malloc(n * sizeof(Word)));
    if (!ptr) {
      throw std::bad_alloc();
    }
    return ptr;
  }

  Words::Words():
    con_el_(0),
    size_(0),
    the_words_(nullptr)
  {}

  Words::Words(size_t size):
    con_el_(0),
    size_(size),
    the_words_(allocateWord(size))
  {}

  Words::Words(const Words& rhs):
    con_el_(0),
    size_(rhs.size_),
    the_words_(allocateWord(size_))
  {
    try {
      for (; con_el_ < rhs.con_el_; con_el_++) {
        ::new (static_cast< void* >(the_words_ + con_el_)) Word(rhs.the_words_[con_el_]);
      }
    } catch (...) {
      for (size_t i = 0; i < con_el_; i++) {
        the_words_[i].~Word();
      }
      std::free(the_words_);
      the_words_ = nullptr;
      con_el_ = 0;
      size_ = 0;
      throw;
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
    for (size_t i = 0; i < con_el_; i++) {
      the_words_[i].~Word();
    }
    std::free(the_words_);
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
    if (con_el_ < size_) {
      ::new (static_cast< void* >(the_words_ + con_el_)) Word(el);
      con_el_++;
      return;
    }

    if (size_ == std::numeric_limits< size_t >::max()) {
      throw std::logic_error("Words::add(const Word&): Overflow");
    }
    Word* res = allocateWord(size_ + 1);
    try {
      ::new (static_cast< void* >(res + con_el_)) Word(el);
    } catch (...) {
      std::free(res);
      throw;
    }

    for (size_t i = 0; i < con_el_; i++) {
      ::new (static_cast< void* >(res + i)) Word(std::move(the_words_[i]));
    }
    for (size_t i = 0; i < con_el_; i++) {
      the_words_[i].~Word();
    }
    std::free(the_words_);
    std::swap(the_words_, res);
    size_++;
    con_el_++;
  }

  void Words::rem() noexcept
  {
    the_words_[--con_el_].~Word();
  }
}
