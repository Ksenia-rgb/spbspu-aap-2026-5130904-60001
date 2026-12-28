#include <iostream>
#include <istream>
#include <cstddef>
#include <new>
#include <cctype>
#include <stdexcept>
#include <limits>
#include <utility>
#include <cstring>

namespace grebenshchikov
{
  constexpr size_t initial_capacity = 16;
  constexpr size_t alphabet_size = 26;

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

  size_t getNextCapacity(size_t capacity);
  bool isSpace(char ch);
  size_t readStr(std::istream &in, String *&words, bool (*is_separator)(char));
  char *readStr(std::istream &in, size_t &size);
  std::istream &readStr(std::istream &in, String &str);
  char *latRmv(const char *src, char *result);
  char *shrSym(const char *str, char *result);
}

grebenshchikov::String::String():
  str_(new char[initial_capacity]),
  size_(0),
  capacity_(initial_capacity)
{
  str_[0] = '\0';
}

grebenshchikov::String::String(const String &other):
  str_(new char[other.size_ + 1]),
  size_(other.size_),
  capacity_(size_ + 1)
{
  std::memcpy(str_, other.cStr(), capacity_);
}

grebenshchikov::String::String(String &&other) noexcept:
  str_(other.str_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.str_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

grebenshchikov::String::String(const char *const str):
  str_(nullptr),
  size_(std::strlen(str)),
  capacity_(size_ + 1)
{
  str_ = new char[capacity_];
  std::memcpy(str_, str, capacity_);
}

grebenshchikov::String::~String()
{
  delete[] str_;
}

grebenshchikov::String &grebenshchikov::String::operator=(const String &other)
{
  if (this != &other)
  {
    String copy(other);
    *this = std::move(copy);
  }
  return *this;
}

grebenshchikov::String &grebenshchikov::String::operator=(String &&other) noexcept
{
  if (this != &other)
  {
    delete[] str_;
    str_ = other.str_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.str_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

char &grebenshchikov::String::operator[](size_t index)
{
  return data()[index];
}

const char &grebenshchikov::String::operator[](size_t index) const
{
  return data()[index];
}

size_t grebenshchikov::getNextCapacity(size_t capacity)
{
  constexpr size_t growth_factor = 2;
  if (capacity > std::numeric_limits< size_t >::max() / growth_factor)
  {
    throw std::bad_alloc();
  }
  return capacity == 0 ? initial_capacity : capacity * growth_factor;
}

void grebenshchikov::String::extend()
{
  const size_t new_capacity = getNextCapacity(capacity_);
  char *const new_str = new char[new_capacity];
  std::memcpy(new_str, cStr(), size_ + 1);
  delete[] str_;
  str_ = new_str;
  capacity_ = new_capacity;
}

void grebenshchikov::String::insert(size_t index, char ch)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index\n");
  }
  if (size_ + 1 >= capacity_)
  {
    extend();
  }
  for (size_t i = size_; i > index; --i)
  {
    str_[i] = str_[i - 1];
  }
  str_[index] = ch;
  ++size_;
  str_[size_] = '\0';
}

void grebenshchikov::String::erase(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid removal index\n");
  }
  for (size_t i = index; i < size_; ++i)
  {
    str_[i] = str_[i + 1];
  }
  --size_;
}

size_t grebenshchikov::String::size() const
{
  return size_;
}

const char *grebenshchikov::String::cStr() const
{
  return str_ == nullptr ? "" : str_;
}

char *grebenshchikov::String::data()
{
  if (str_ == nullptr)
  {
    extend();
  }
  return str_;
}

const char *grebenshchikov::String::data() const
{
  return cStr();
}

std::istream &grebenshchikov::readStr(std::istream &in, String &str)
{
  String result;
  char ch = 0;
  while (in.get(ch) && ch != '\n')
  {
    result.insert(result.size(), ch);
  }
  if (in.eof() && !in.bad() && result.size() != 0)
  {
    in.clear(in.rdstate() & ~std::ios_base::failbit);
  }
  str = std::move(result);
  return in;
}

char *grebenshchikov::readStr(std::istream &in, size_t &size)
{
  String str;
  readStr(in, str);
  size = str.size();
  char *const result = new char[size + 1];
  std::memcpy(result, str.cStr(), size + 1);
  return result;
}

bool grebenshchikov::isSpace(char ch)
{
  return std::isspace(static_cast< unsigned char >(ch)) != 0;
}

size_t grebenshchikov::readStr(std::istream &in, String *&words, bool (*const is_separator)(char))
{
  size_t count = 0;
  size_t capacity = 0;
  bool new_word = true;
  char ch = 0;
  while (in.get(ch) && ch != '\n')
  {
    if (is_separator(ch))
    {
      new_word = true;
      continue;
    }
    if (new_word)
    {
      if (count == capacity)
      {
        const size_t new_capacity = getNextCapacity(capacity);
        String *const new_words = new String[new_capacity];
        for (size_t i = 0; i < count; ++i)
        {
          new_words[i] = std::move(words[i]);
        }
        delete[] words;
        words = new_words;
        capacity = new_capacity;
      }
      ++count;
      new_word = false;
    }
    String &word = words[count - 1];
    word.insert(word.size(), ch);
  }
  return count;
}

char *grebenshchikov::latRmv(const char *const src, char *const result)
{
  size_t j = 0;
  for (size_t i = 0; src[i] != '\0'; ++i)
  {
    const unsigned char ch = src[i];
    if (!std::isalpha(ch))
    {
      result[j++] = src[i];
    }
  }
  result[j] = '\0';
  return result;
}

char *grebenshchikov::shrSym(const char *const str, char *const result)
{
  size_t j = 0;
  for (char letter = 'a'; letter <= 'z'; ++letter)
  {
    size_t i = 0;
    while (str[i] != '\0' && std::tolower(static_cast< unsigned char >(str[i])) != letter)
    {
      ++i;
    }
    if (str[i] == '\0')
    {
      result[j++] = letter;
    }
  }
  result[j] = '\0';
  return result;
}

int main()
{
  grebenshchikov::String *words = nullptr;
  try
  {
    const size_t count = grebenshchikov::readStr(std::cin, words, grebenshchikov::isSpace);
    if (count == 0)
    {
      std::cerr << "Empty input\n";
      return 1;
    }

    char shr_res[grebenshchikov::alphabet_size + 1] = {};
    for (size_t i = 0; i < count; ++i)
    {
      const grebenshchikov::String &word = words[i];
      char *const lat_res = new char[word.size() + 1];
      std::cout << grebenshchikov::latRmv(word.cStr(), lat_res) << '\n';
      std::cout << grebenshchikov::shrSym(word.cStr(), shr_res) << '\n';
      delete[] lat_res;
    }
  }
  catch (const std::bad_alloc &)
  {
    delete[] words;
    std::cerr << "Not enough memory\n";
    return 1;
  }
  delete[] words;
  return 0;
}
