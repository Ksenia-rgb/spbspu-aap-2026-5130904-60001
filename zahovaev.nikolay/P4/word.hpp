#ifndef WORD_HPP
#define WORD_HPP
#include <cstddef>

namespace zahovaev {
  struct Word {
  public:
    Word();
    Word(size_t size, char field);
    Word(const Word& rhs);
    Word(Word&& rhs) noexcept;
    Word(const char* begin, size_t size);
    ~Word();
    Word& operator=(Word&& rhs) noexcept;
    Word& operator=(const Word& rhs);

    Word expand() const;
    void add(char el);
    void add(char el, size_t i);
    void rem() noexcept;
    void rem(size_t i) noexcept;
    size_t getSize() const;
    size_t getCon() const;
    char getChar(size_t i) const noexcept;
    char* getStr() const;
  private:
    size_t con_el_;
    size_t size_;
    char* the_word_;
  };
}
#endif
