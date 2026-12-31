#include "ascii-string.hpp"
#include <cstddef>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace nosov
{
  const std::size_t start_capacity = 16;
  const std::size_t growth_factor = 2;

  std::size_t nextCapacity(std::size_t capacity)
  {
    if (capacity > (std::numeric_limits< std::size_t >::max() - 1) / growth_factor)
    {
      throw std::bad_alloc();
    }
    return capacity == 0 ? start_capacity : capacity * growth_factor;
  }
}

nosov::AsciiString::AsciiString():
  buffer_(nullptr),
  size_(0),
  capacity_(0)
{}

nosov::AsciiString::~AsciiString()
{
  delete[] buffer_;
}

nosov::AsciiString::AsciiString(const AsciiString& other):
  buffer_(new char[other.size_ + 1]),
  size_(other.size_),
  capacity_(other.size_)
{
  for (std::size_t i = 0; i <= size_; ++i)
  {
    buffer_[i] = other.cStr()[i];
  }
}

nosov::AsciiString::AsciiString(AsciiString&& other) noexcept:
  buffer_(other.buffer_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.buffer_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

nosov::AsciiString& nosov::AsciiString::operator=(const AsciiString& other)
{
  if (this != &other)
  {
    AsciiString copy(other);
    *this = std::move(copy);
  }
  return *this;
}

nosov::AsciiString& nosov::AsciiString::operator=(AsciiString&& other) noexcept
{
  if (this != &other)
  {
    delete[] buffer_;
    buffer_ = other.buffer_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.buffer_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

std::size_t nosov::AsciiString::size() const
{
  return size_;
}

const char* nosov::AsciiString::cStr() const
{
  return buffer_ == nullptr ? "" : buffer_;
}

char* nosov::AsciiString::data()
{
  if (buffer_ == nullptr)
  {
    grow();
  }
  return buffer_;
}

const char* nosov::AsciiString::data() const
{
  return cStr();
}

char& nosov::AsciiString::operator[](std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Wrong index");
  }
  return buffer_[index];
}

const char& nosov::AsciiString::operator[](std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Wrong index");
  }
  return buffer_[index];
}

void nosov::AsciiString::grow()
{
  const std::size_t new_capacity = nextCapacity(capacity_);
  char* const new_buffer = new char[new_capacity + 1];
  for (std::size_t i = 0; i <= size_; ++i)
  {
    new_buffer[i] = cStr()[i];
  }
  delete[] buffer_;
  buffer_ = new_buffer;
  capacity_ = new_capacity;
}

void nosov::AsciiString::insert(std::size_t pos, char symbol)
{
  if (pos > size_)
  {
    throw std::out_of_range("Wrong position");
  }
  if (size_ == capacity_)
  {
    grow();
  }
  for (std::size_t i = size_; i > pos; --i)
  {
    buffer_[i] = buffer_[i - 1];
  }
  buffer_[pos] = symbol;
  ++size_;
  buffer_[size_] = '\0';
}

void nosov::AsciiString::erase(std::size_t pos)
{
  if (pos >= size_)
  {
    throw std::out_of_range("Wrong position");
  }
  for (std::size_t i = pos; i < size_; ++i)
  {
    buffer_[i] = buffer_[i + 1];
  }
  --size_;
}

namespace nosov
{
  void growWords(AsciiString*& words, std::size_t count, std::size_t& capacity)
  {
    capacity = nextCapacity(capacity);
    AsciiString* const expanded = new AsciiString[capacity];
    for (std::size_t i = 0; i < count; ++i)
    {
      expanded[i] = std::move(words[i]);
    }
    delete[] words;
    words = expanded;
  }
}
