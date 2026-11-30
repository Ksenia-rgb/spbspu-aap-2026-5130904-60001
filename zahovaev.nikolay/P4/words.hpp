#ifndef WORDS_HPP_FILE
#define WORDS_HPP_FILE


namespace zahovaev {
struct words {
public:
	words();
  words(const size_t size, const char field);
  words(const words& rhs);
  words(const char* rhs, size_t size);
  ~words();
  words& operator=(words&& rhs) noexcept;
  words& operator=(const words& rhs);

  words expand();
  words add(char el);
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
