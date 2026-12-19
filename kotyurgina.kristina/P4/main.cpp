#include <cstdlib>
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace kotyurgina {
  const size_t initialCapacity = 16;

  char *readLine();
  int hasSame(const char *str1, const char *str2);
  size_t countUniqueLatin(const char *str);

  struct AsciiString {
    AsciiString();
    AsciiString(const AsciiString &other);
    AsciiString(AsciiString &&other) noexcept;
    AsciiString &operator=(const AsciiString &other);
    AsciiString &operator=(AsciiString &&other) noexcept;
    ~AsciiString();
    void insert(size_t pos, char ch);
    void erase(size_t pos);
    char &operator[](size_t pos);
    const char &operator[](size_t pos) const;
    const char *cStr() const;
    char *data();
    const char *data() const;
    size_t size() const;

  private:
    size_t size_;
    size_t capacity_;
    char *data_;
    void grow();
  };

  int isSpace(int ch);

  std::istream &readLine(std::istream &in, AsciiString &str);

  void appendWord(AsciiString *&words, size_t &count, AsciiString &word);
  AsciiString *readWords(std::istream &in, size_t &count, int (*isSeparator)(int));
}

char *kotyurgina::readLine()
{
  const size_t maxCapacity = std::numeric_limits< size_t >::max();
  size_t capacity = initialCapacity;

  char *str = static_cast< char * >(std::malloc(capacity));
  if (str == nullptr) {
    return nullptr;
  }

  size_t size = 0;
  char ch = '\0';

  while (std::cin.get(ch) && ch != '\n') {
    if (size + 1 >= capacity) {
      if (capacity > maxCapacity / 2) {
        std::free(str);
        return nullptr;
      }

      const size_t new_capacity = capacity * 2;
      char *const new_str = static_cast< char * >(std::malloc(new_capacity));

      if (new_str == nullptr) {
        std::free(str);
        return nullptr;
      }

      for (size_t i = 0; i < size; ++i) {
        new_str[i] = str[i];
      }

      std::free(str);
      str = new_str;
      capacity = new_capacity;
    }

    str[size] = ch;
    ++size;
  }
  if (!std::cin) {
    std::free(str);
    return nullptr;
  }

  str[size] = '\0';
  return str;
}

int kotyurgina::hasSame(const char *str1, const char *str2)
{
  for (size_t i = 0; str1[i] != '\0'; ++i) {
    for (size_t j = 0; str2[j] != '\0'; ++j) {
      if (str1[i] == str2[j]) {
        return 1;
      }
    }
  }
  return 0;
}

size_t kotyurgina::countUniqueLatin(const char *str)
{
  const size_t latin_count = 52;
  char res[latin_count]{};
  size_t count = 0;

  for (size_t i = 0; str[i] != '\0'; ++i) {
    const unsigned char ch = static_cast< unsigned char >(str[i]);

    if (std::isalpha(ch) == 0) {
      continue;
    }

    bool found = false;
    for (size_t j = 0; j < count; ++j) {
      if (res[j] == str[i]) {
        found = true;
        break;
      }
    }

    if (!found) {
      res[count] = str[i];
      ++count;
    }
  }

  return count;
}

kotyurgina::AsciiString::AsciiString():
  size_(0),
  capacity_(initialCapacity),
  data_(new char[capacity_])
{
  data_[0] = '\0';
}

kotyurgina::AsciiString::~AsciiString()
{
  delete[] data_;
}

kotyurgina::AsciiString::AsciiString(const AsciiString &other):
  size_(other.size_),
  capacity_(other.capacity_ == 0 ? initialCapacity : other.capacity_),
  data_(new char[capacity_])
{
  for (size_t i = 0; i < size_; ++i) {
    data_[i] = other.data_[i];
  }
  data_[size_] = '\0';
}

kotyurgina::AsciiString &kotyurgina::AsciiString::operator=(const AsciiString &other)
{
  if (this != &other) {
    const size_t new_capacity = other.capacity_ == 0 ? initialCapacity : other.capacity_;
    char *const new_data = new char[new_capacity];

    for (size_t i = 0; i < other.size_; ++i) {
      new_data[i] = other.data_[i];
    }
    new_data[other.size_] = '\0';

    delete[] data_;

    data_ = new_data;
    size_ = other.size_;
    capacity_ = new_capacity;
  }
  return *this;
}

kotyurgina::AsciiString::AsciiString(AsciiString &&other) noexcept:
  size_(other.size_),
  capacity_(other.capacity_),
  data_(other.data_)
{
  other.size_ = 0;
  other.capacity_ = 0;
  other.data_ = nullptr;
}

kotyurgina::AsciiString &kotyurgina::AsciiString::operator=(AsciiString &&other) noexcept
{
  if (this != &other) {
    delete[] data_;

    size_ = other.size_;
    capacity_ = other.capacity_;
    data_ = other.data_;

    other.size_ = 0;
    other.capacity_ = 0;
    other.data_ = nullptr;
  }
  return *this;
}

void kotyurgina::AsciiString::grow()
{
  if (capacity_ > std::numeric_limits< size_t >::max() / 2) {
    throw std::length_error("String is too long");
  }

  const size_t new_capacity = capacity_ == 0 ? initialCapacity : capacity_ * 2;
  char *const new_data = new char[new_capacity];

  for (size_t i = 0; i < size_; ++i) {
    new_data[i] = data_[i];
  }
  new_data[size_] = '\0';

  delete[] data_;

  data_ = new_data;
  capacity_ = new_capacity;
}

void kotyurgina::AsciiString::insert(size_t pos, char ch)
{
  if (pos > size_) {
    throw std::out_of_range("Invalid position");
  }

  if (size_ + 1 >= capacity_) {
    grow();
  }

  for (size_t i = size_; i > pos; --i) {
    data_[i] = data_[i - 1];
  }

  data_[pos] = ch;
  ++size_;
  data_[size_] = '\0';
}

void kotyurgina::AsciiString::erase(size_t pos)
{
  if (pos >= size_) {
    throw std::out_of_range("Invalid position");
  }

  for (size_t i = pos; i + 1 < size_; ++i) {
    data_[i] = data_[i + 1];
  }

  --size_;
  data_[size_] = '\0';
}

char &kotyurgina::AsciiString::operator[](size_t pos)
{
  if (pos >= size_) {
    throw std::out_of_range("Invalid position");
  }
  return data_[pos];
}

const char &kotyurgina::AsciiString::operator[](size_t pos) const
{
  if (pos >= size_) {
    throw std::out_of_range("Invalid position");
  }
  return data_[pos];
}

const char *kotyurgina::AsciiString::cStr() const
{
  return data_ == nullptr ? "" : data_;
}

char *kotyurgina::AsciiString::data()
{
  if (data_ == nullptr) {
    grow();
  }
  return data_;
}

const char *kotyurgina::AsciiString::data() const
{
  return cStr();
}

size_t kotyurgina::AsciiString::size() const
{
  return size_;
}

std::istream &kotyurgina::readLine(std::istream &in, AsciiString &str)
{
  while (str.size() != 0) {
    str.erase(str.size() - 1);
  }

  char ch = '\0';

  while (in.get(ch) && ch != '\n') {
    str.insert(str.size(), ch);
  }

  return in;
}

void kotyurgina::appendWord(AsciiString *&words, size_t &count, AsciiString &word)
{
  if (count >= std::numeric_limits< size_t >::max() / sizeof(AsciiString)) {
    throw std::length_error("Too many words");
  }

  AsciiString *const new_words = new AsciiString[count + 1];

  for (size_t i = 0; i < count; ++i) {
    new_words[i] = static_cast< AsciiString && >(words[i]);
  }

  new_words[count] = static_cast< AsciiString && >(word);

  delete[] words;
  words = new_words;
  ++count;
}

kotyurgina::AsciiString *kotyurgina::readWords(std::istream &in, size_t &count, int (*isSeparator)(int))
{
  AsciiString *words = nullptr;
  count = 0;

  try {
    AsciiString word;
    char ch = '\0';

    while (in.get(ch) && ch != '\n') {
      if (isSeparator(ch) != 0) {
        if (word.size() != 0) {
          appendWord(words, count, word);
        }
      } else {
        word.insert(word.size(), ch);
      }
    }

    if (!in) {
      delete[] words;
      count = 0;
      return nullptr;
    }

    if (word.size() != 0) {
      appendWord(words, count, word);
    }
  } catch (...) {
    delete[] words;
    count = 0;
    throw;
  }

  return words;
}

int kotyurgina::isSpace(int ch)
{
  if (ch == ' ' || ch == '\t' || ch == '\n' ||
      ch == '\r' || ch == '\v' || ch == '\f') {
    return 1;
  }
  return 0;
}

int main()
{
  size_t count = 0;
  kotyurgina::AsciiString *words = nullptr;

  try {
    words = kotyurgina::readWords(std::cin, count, kotyurgina::isSpace);

    if (!std::cin) {
      std::cerr << "Input or memory allocation error\n";
      return 1;
    }

    for (size_t i = 0; i < count; ++i) {
      std::cout << kotyurgina::hasSame(words[i].cStr(), "abs") << '\n';
      std::cout << kotyurgina::countUniqueLatin(words[i].cStr()) << '\n';
    }
  } catch (const std::exception &) {
    delete[] words;
    std::cerr << "Input or memory allocation error\n";
    return 1;
  }

  delete[] words;
  return 0;
}
