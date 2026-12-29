#include "words.hpp"
#include <iostream>
#include <limits>

namespace zahovaev {
  void uniTwo(const char* str1, const size_t size1, const char* str2, const size_t size2, char* buff) noexcept
  {
    size_t min_size = size1;
    size_t max_size = size2;
    const char* max_str = str2;
    if (size1 > size2) {
      min_size = size2;
      max_size = size1;
      max_str = str1;
    }
    size_t j = 0;
    size_t i = 0;
    for (; i < min_size; i++) {
      buff[j++] = str1[i];
      buff[j++] = str2[i];
    }
    for (; i < max_size; i++) {
      buff[j++] = max_str[i];
    }
  }

  size_t countDigits(const char* str, const size_t size) noexcept
  {
    size_t cnt = 0;
    for (size_t i = 0; i < size; i++) {
      if (std::isdigit(static_cast< unsigned char >(str[i]))) {
        cnt++;
      }
    }
    return cnt;
  }

  size_t digitsFromWords(const char* str, const size_t size, char* buff) noexcept
  {
    size_t cnt = 0;
    for (size_t i = 0; i < size; i++) {
      if (std::isdigit(static_cast< unsigned char >(str[i]))) {
        buff[cnt++] = str[i];
      }
    }
    return cnt;
  }

  void dgtSnd(const char* str1, const size_t size1, const char* str2, const size_t size2, char* buff) noexcept
  {
    const size_t count_digits = digitsFromWords(str2, size2, buff);
    for (size_t i = size1 + count_digits-1; i >= size1; i--) {
      buff[i] = buff[i - size1];
    }
    for (size_t i = 0; i < size1; i++) {
      buff[i] = str1[i];
    }
  }
}

int main()
{
  try {
    char el = '0';
    zahovaev::Word first_words;
    const char* argument = "abvgd ef123\0"; 
    const zahovaev::Word second_words(argument, 11);
    while (std::cin >> std::noskipws >> el && el != '\n') {
      first_words.add(el);
    }

    if (!std::cin) {
      std::cerr << "What do you do with my stdin((";
      return 1;
    }
    if (first_words.getCon() > std::numeric_limits< size_t >::max() - second_words.getCon()) {
      std::cerr << "Overflow\n";
      return 1;
    }

    const zahovaev::Word third_words(first_words.getCon() + second_words.getCon(), '0');
    zahovaev::uniTwo(
        first_words.getStr(), first_words.getCon(), second_words.getStr(), second_words.getCon(), third_words.getStr());

    for (size_t i = 0; i < third_words.getCon(); i++) {
      std::cout << third_words.getChar(i);
    }
    std::cout << "\n";

    const zahovaev::Word fourst_words(
        second_words.getCon() + zahovaev::countDigits(first_words.getStr(), first_words.getCon()), '0');
    zahovaev::dgtSnd(second_words.getStr(), second_words.getCon(), first_words.getStr(), first_words.getCon(),
        fourst_words.getStr());

    for (size_t i = 0; i < fourst_words.getCon(); i++) {
      std::cout << fourst_words.getChar(i);
    }
    std::cout << "\n";

  } catch (const std::bad_alloc& e) {
    std::cerr << "Bad allocation\n";
    return 1;
  } catch (const std::logic_error& e) {
    std::cerr << "Overflow\n";
    return 1;
  }
}
