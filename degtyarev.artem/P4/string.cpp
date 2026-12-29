#include "string.hpp"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace degtyarev
{
  String::String():
    str_(new char[1]{}),
    size_(0),
    capacity_(1)
  {}

  String::String(const String &other):
    str_(new char[other.size_ + 1]),
    size_(other.size_),
    capacity_(other.size_ + 1)
  {
    for (size_t i = 0; i <= size_; ++i)
    {
      str_[i] = other.str_[i];
    }
  }

  String::String(String &&other):
    String()
  {
    swap(other);
  }

  String::~String()
  {
    delete[] str_;
  }

  String &String::operator=(const String &other)
  {
    if (this != &other)
    {
      String tmp(other);
      swap(tmp);
    }
    return *this;
  }

  String &String::operator=(String &&other) noexcept
  {
    if (this != &other)
    {
      swap(other);
      other.size_ = 0;
      other.str_[0] = '\0';
    }
    return *this;
  }

  void String::swap(String &other) noexcept
  {
    std::swap(str_, other.str_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void String::resize()
  {
    if (capacity_ > std::numeric_limits< size_t >::max() - capacity_)
    {
      throw std::bad_alloc();
    }
    const size_t new_capacity = capacity_ + capacity_;
    char *const new_str = new char[new_capacity];
    for (size_t i = 0; i <= size_; ++i)
    {
      new_str[i] = str_[i];
    }
    delete[] str_;
    str_ = new_str;
    capacity_ = new_capacity;
  }

  void String::pushBack(char c)
  {
    insert(size_, c);
  }

  void String::insert(size_t pos, char c)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Invalid position");
    }
    if (size_ + 1 == capacity_)
    {
      resize();
    }
    for (size_t i = size_; i > pos; --i)
    {
      str_[i] = str_[i - 1];
    }
    str_[pos] = c;
    ++size_;
    str_[size_] = '\0';
  }

  void String::erase(size_t pos, size_t count)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Invalid position");
    }
    count = std::min(count, size_ - pos);
    size_ -= count;
    for (size_t i = pos; i <= size_; ++i)
    {
      str_[i] = str_[i + count];
    }
  }

  char &String::operator[](size_t pos)
  {
    return str_[pos];
  }

  const char &String::operator[](size_t pos) const
  {
    return str_[pos];
  }

  size_t String::size() const noexcept
  {
    return size_;
  }

  const char *String::cStr() const noexcept
  {
    return str_;
  }

  char *String::data() noexcept
  {
    return str_;
  }

  const char *String::data() const noexcept
  {
    return str_;
  }
}
