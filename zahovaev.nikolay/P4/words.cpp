#include "words.hpp"
#include <iostream>
#include <limits>

namespace zahovaev {
  Words::Words():
    con_el(0),
    size(0),
    the_words(nullptr)
  {}

  Words::Words(const size_t size, const char field):
    con_el(size),
    size(size),
    the_words(new char[size])
  {
    for (size_t i = 0; i < size; i++) {
      the_words[i] = field;
    }
  }

  Words::Words(const Words& rhs):
    con_el(rhs.con_el),
    size(rhs.size),
    the_words(new char[rhs.size])
  {
    for (size_t i = 0; i < con_el; i++) {
      the_words[i] = rhs.the_words[i];
    }
  }

  Words::Words(const char* rhs, size_t size):
    con_el(size),
    size(size),
    the_words(new char[size])
  {
    for (size_t i = 0; i < size; i++) {
      the_words[i] = rhs[i];
    }
  }

  Words& Words::operator=(Words&& rhs) noexcept
  {
    std::swap(the_words, rhs.the_words);
    std::swap(size, rhs.size);
    std::swap(con_el, rhs.con_el);
    return *this;
  }

  Words& Words::operator=(const Words& rhs)
  {
    Words res(rhs);
    std::swap(the_words, res.the_words);
    std::swap(size, res.size);
    std::swap(con_el, res.con_el);
    return *this;
  }

  Words::~Words()
  {
    delete[] the_words;
  }

  Words Words::expand()
  {
    if (size > std::numeric_limits< size_t >::max() / 2) {
      throw std::logic_error("Words::expand: Overflow");
    }
    Words res(size * 2 + (size == 0), '0');
    for (size_t i = 0; i < con_el; i++) {
      res.the_words[i] = the_words[i];
    }
    std::swap(the_words, res.the_words);
    std::swap(size, res.size);
    return *this;
  }

  Words Words::add(char el)
  {
    Words res(*this);
    if (con_el >= size) {
      res = res.expand();
    }
    res.the_words[con_el++] = el;
    std::swap(the_words, res.the_words);
    std::swap(size, res.size);
    return *this;
  }

  size_t Words::getSize() const
  {
    return size;
  }

  size_t Words::getCon() const
  {
    return con_el;
  }

  char Words::getChar(const size_t i) const noexcept
  {
    return the_words[i];
  }

  char* Words::getStr() const
  {
    return the_words;
  }
}

