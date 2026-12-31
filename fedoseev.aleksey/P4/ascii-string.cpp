#include "ascii-string.hpp"
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <utility>
#include "expand.hpp"

fedoseev::AsciiString::AsciiString() noexcept:
  data_(nullptr),
  size_(0),
  capacity_(0)
{}

fedoseev::AsciiString::AsciiString(const AsciiString& other):
  AsciiString(other.cStr())
{}

fedoseev::AsciiString::AsciiString(AsciiString&& other) noexcept:
  AsciiString()
{
  swap(other);
}

fedoseev::AsciiString::AsciiString(const char* str):
  AsciiString()
{
  const size_t length = std::strlen(str);
  reserve(length + 1);
  for (size_t i = 0; i < length; ++i)
  {
    data_[i] = str[i];
  }
  data_[length] = '\0';
  size_ = length;
}

fedoseev::AsciiString::~AsciiString()
{
  std::free(data_);
}

fedoseev::AsciiString& fedoseev::AsciiString::operator=(const AsciiString& other)
{
  AsciiString temp(other);
  swap(temp);
  return *this;
}

fedoseev::AsciiString& fedoseev::AsciiString::operator=(AsciiString&& other) noexcept
{
  swap(other);
  return *this;
}

char& fedoseev::AsciiString::operator[](size_t index)
{
  return data_[index];
}

const char& fedoseev::AsciiString::operator[](size_t index) const
{
  return data_[index];
}

void fedoseev::AsciiString::insert(size_t position, char symbol)
{
  if (position > size_)
  {
    throw std::out_of_range("Bad position");
  }
  if (size_ + 2 > capacity_)
  {
    const size_t default_capacity = 16;
    reserve(capacity_ == 0 ? default_capacity : capacity_ * 2);
  }
  for (size_t i = size_ + 1; i > position; --i)
  {
    data_[i] = data_[i - 1];
  }
  data_[position] = symbol;
  ++size_;
}

void fedoseev::AsciiString::erase(size_t position)
{
  if (position >= size_)
  {
    throw std::out_of_range("Bad position");
  }
  for (size_t i = position; i < size_; ++i)
  {
    data_[i] = data_[i + 1];
  }
  --size_;
}

size_t fedoseev::AsciiString::size() const noexcept
{
  return size_;
}

bool fedoseev::AsciiString::empty() const noexcept
{
  return size_ == 0;
}

char* fedoseev::AsciiString::data() noexcept
{
  return data_;
}

const char* fedoseev::AsciiString::cStr() const noexcept
{
  return data_ ? data_ : "";
}

void fedoseev::AsciiString::swap(AsciiString& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void fedoseev::AsciiString::reserve(size_t capacity)
{
  char* const temp = expand(cStr(), capacity);
  if (!temp)
  {
    throw std::bad_alloc();
  }
  std::free(data_);
  data_ = temp;
  capacity_ = capacity;
}
