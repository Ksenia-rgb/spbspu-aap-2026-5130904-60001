#ifndef WORDS_HPP
#define WORDS_HPP
#include "word.hpp"

namespace zahovaev {
  class Words {
  public:
    Words();
    Words(const Words& rhs);
    Words(Words&& rhs) noexcept;
    ~Words();
    Words& operator=(Words&& rhs) noexcept;
    Words& operator=(const Words& rhs);

    size_t getCon() const;
    size_t getSize() const;
    Word* getWords() const;
    void add(const Word& el);
    void rem() noexcept;
  private:
    Words(size_t size);
    size_t con_el_;
    size_t size_;
    Word* the_words_;
  };
}

#endif
