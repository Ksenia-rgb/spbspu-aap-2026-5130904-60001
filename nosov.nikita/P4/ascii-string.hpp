#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP

#include <cstddef>
#include <iosfwd>

namespace nosov
{
  class AsciiString
  {
  public:
    AsciiString();
    ~AsciiString();
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;

    std::size_t size() const;
    const char* cStr() const;
    char* data();
    const char* data() const;
    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;
    void insert(std::size_t pos, char symbol);
    void erase(std::size_t pos);

  private:
    char* buffer_;
    std::size_t size_;
    std::size_t capacity_;
    void grow();
  };

  void growWords(AsciiString*& words, std::size_t count, std::size_t& capacity);
  char* readLine(std::istream& in);
  std::istream& readLine(std::istream& in, AsciiString& line);
  AsciiString* readLine(std::istream& in, std::size_t& count, bool (*separator)(char));
}

#endif
