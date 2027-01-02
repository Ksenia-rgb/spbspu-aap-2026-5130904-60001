#ifndef STRING_HPP
#define STRING_HPP

#include <cstddef>

namespace degtyarev
{
  class String
  {
  public:
    String();
    String(const String &other);
    String(String &&other);
    ~String();

    String &operator=(const String &other);
    String &operator=(String &&other) noexcept;

    void pushBack(char c);
    void insert(size_t pos, char c);
    void erase(size_t pos, size_t count = 1);
    char &operator[](size_t pos);
    const char &operator[](size_t pos) const;

    size_t size() const noexcept;
    const char *cStr() const noexcept;
    char *data() noexcept;
    const char *data() const noexcept;
  private:
    char *str_;
    size_t size_;
    size_t capacity_;

    void resize();
    void swap(String &other) noexcept;
  };
}

#endif
