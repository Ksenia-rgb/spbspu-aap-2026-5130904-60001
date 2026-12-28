#include "string.hpp"
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <utility>
#include "array-growth.hpp"

grebenshchikov::String::String():
  str_(new char[initial_capacity]),
  size_(0),
  capacity_(initial_capacity)
{
  str_[0] = '\0';
}

grebenshchikov::String::String(const String &other):
  str_(new char[other.size_ + 1]),
  size_(other.size_),
  capacity_(size_ + 1)
{
  std::memcpy(str_, other.cStr(), capacity_);
}

grebenshchikov::String::String(String &&other) noexcept:
  str_(other.str_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.str_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

grebenshchikov::String::String(const char *const str):
  str_(nullptr),
  size_(std::strlen(str)),
  capacity_(size_ + 1)
{
  str_ = new char[capacity_];
  std::memcpy(str_, str, capacity_);
}

grebenshchikov::String::~String()
{
  delete[] str_;
}

grebenshchikov::String &grebenshchikov::String::operator=(const String &other)
{
  if (this != &other)
  {
    String copy(other);
    *this = std::move(copy);
  }
  return *this;
}

grebenshchikov::String &grebenshchikov::String::operator=(String &&other) noexcept
{
  if (this != &other)
  {
    delete[] str_;
    str_ = other.str_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.str_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

char &grebenshchikov::String::operator[](size_t index)
{
  return data()[index];
}

const char &grebenshchikov::String::operator[](size_t index) const
{
  return data()[index];
}

void grebenshchikov::String::insert(size_t index, char ch)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index\n");
  }
  if (size_ + 1 >= capacity_)
  {
    extend();
  }
  for (size_t i = size_; i > index; --i)
  {
    str_[i] = str_[i - 1];
  }
  str_[index] = ch;
  ++size_;
  str_[size_] = '\0';
}

void grebenshchikov::String::erase(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid removal index\n");
  }
  for (size_t i = index; i < size_; ++i)
  {
    str_[i] = str_[i + 1];
  }
  --size_;
}

size_t grebenshchikov::String::size() const
{
  return size_;
}

const char *grebenshchikov::String::cStr() const
{
  return str_ == nullptr ? "" : str_;
}

char *grebenshchikov::String::data()
{
  if (str_ == nullptr)
  {
    extend();
  }
  return str_;
}

const char *grebenshchikov::String::data() const
{
  return cStr();
}
