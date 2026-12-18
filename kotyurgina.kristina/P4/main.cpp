#include <cstdlib>
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace kotyurgina
{
  char* readLine();
  int hasSame(const char* str1, const char* str2);
  size_t countUniqueLatin(const char* str);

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
    const char *c_str() const;
    char *data();
    const char *data() const;
    size_t size() const;

  private:
    size_t size_;
    size_t capacity_;
    char *data_;
    void grow();
  };

  std::istream &readLine(std::istream &in, AsciiString &str);
}

char* kotyurgina::readLine()
{
  const size_t initialCapacity = 16;
  const size_t maxCapacity = std::numeric_limits< size_t >::max();
  size_t capacity = initialCapacity;

  char* str = static_cast< char* >(std::malloc(capacity));
  if (str == nullptr)
  {
    return nullptr;
  }

  size_t size = 0;
  char ch = '\0';

  while (std::cin.get(ch) && ch != '\n')
  {
    if (size + 1 >= capacity)
    {
      if (capacity > maxCapacity / 2)
      {
        std::free(str);
        return nullptr;
      }

      const size_t new_capacity = capacity * 2;
      char* const new_str = static_cast< char* >(std::malloc(new_capacity));

      if (new_str == nullptr)
      {
        std::free(str);
        return nullptr;
      }

      for (size_t i = 0; i < size; ++i)
      {
        new_str[i] = str[i];
      }

      std::free(str);
      str = new_str;
      capacity = new_capacity;
    }

    str[size] = ch;
    ++size;
  }
  if (!std::cin)
  {
    std::free(str);
    return nullptr;
  }

  str[size] = '\0';
  return str;
}

int kotyurgina::hasSame(const char* str1, const char* str2)
{
  for (size_t i = 0; str1[i] != '\0'; ++i)
  {
    for (size_t j = 0; str2[j] != '\0'; ++j)
    {
      if (str1[i] == str2[j])
      {
        return 1;
      }
    }
  }
  return 0;
}

size_t kotyurgina::countUniqueLatin(const char* str)
{
  const size_t latin_count = 52;
  char res[latin_count]{};
  size_t count = 0;

  for (size_t i = 0; str[i] != '\0'; ++i)
  {
    const unsigned char ch = static_cast< unsigned char >(str[i]);

    if (std::isalpha(ch) == 0)
    {
      continue;
    }

    bool found = false;
    for (size_t j = 0; j < count; ++j)
    {
      if (res[j] == str[i])
      {
        found = true;
        break;
      }
    }

    if (!found)
    {
      res[count] = str[i];
      ++count;
    }
  }

  return count;
}

kotyurgina::AsciiString::AsciiString():
  size_(0),
  capacity_(16),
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
  capacity_(other.capacity_ == 0 ? 16 : other.capacity_),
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
    const size_t new_capacity = other.capacity_ == 0 ? 16 : other.capacity_;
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

  const size_t new_capacity = capacity_ == 0 ? 16 : capacity_ * 2;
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

const char *kotyurgina::AsciiString::c_str() const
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
  return c_str();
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

int main()
{
  try {
    kotyurgina::AsciiString str;

    if (!kotyurgina::readLine(std::cin, str)) {
      std::cerr << "Input or memory allocation error\n";
      return 1;
    }

    std::cout << kotyurgina::hasSame(str.c_str(), "abs") << '\n';
    std::cout << kotyurgina::countUniqueLatin(str.c_str()) << '\n';
  } catch (const std::exception &) {
    std::cerr << "Input or memory allocation error\n";
    return 1;
  }

  return 0;
}
