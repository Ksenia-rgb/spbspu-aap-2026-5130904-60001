#ifndef STRING_HPP
#define STRING_HPP

#include <cstddef>

namespace grebenshchikov
{
  class String
  {
  public:
    String();
    String(const String &other);
    String(String &&other) noexcept;
    explicit String(const char *str);
    ~String();

    String &operator=(const String &other);
    String &operator=(String &&other) noexcept;
    char &operator[](size_t index);
    const char &operator[](size_t index) const;

    void insert(size_t index, char ch);
    void erase(size_t index);
    size_t size() const;
    const char *cStr() const;
    char *data();
    const char *data() const;

  private:
    char *str_;
    size_t size_;
    size_t capacity_;

    void extend();
  };
}

#endif
