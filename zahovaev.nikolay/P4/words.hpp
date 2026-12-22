#ifndef WORDS_HPP_FILE
#define WORDS_HPP_FILE
#include <cstddef>
#include <iostream>
#include <limits>

namespace zahovaev {
  struct Words {
  public:
    Words();
    Words(const size_t size, const char field);
    Words(const Words& rhs);
    Words(const char* rhs, size_t size);
    ~Words();
    Words& operator=(Words&& rhs) noexcept;
    Words& operator=(const Words& rhs);

    Words expand();
    Words add(char el);
    size_t getSize() const;
    size_t getCon() const;
    char getChar(const size_t i) const noexcept;
    char* getStr() const;
  private:
    size_t con_el;
    size_t size;
    char* the_words;
  };
}
#endif
