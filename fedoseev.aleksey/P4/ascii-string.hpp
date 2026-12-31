#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>

namespace fedoseev
{
  class AsciiString
  {
  public:
    AsciiString() noexcept;
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    explicit AsciiString(const char* str);
    ~AsciiString();

    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    void insert(size_t position, char symbol);
    void erase(size_t position);
    size_t size() const noexcept;
    bool empty() const noexcept;
    char* data() noexcept;
    const char* cStr() const noexcept;

  private:
    char* data_;
    size_t size_;
    size_t capacity_;

    void swap(AsciiString& other) noexcept;
    void reserve(size_t capacity);
  };
}

#endif
