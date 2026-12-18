#include <iostream>
#include <limits>
#include <cstddef>
#include <stdexcept>

namespace kotyurgina
{
  struct Maximum
  {
    Maximum();
    void operator()(int next);
    int operator()() const;
  private:
    int value_;
    bool has_value_;
  };

  struct SecondMaximum
  {
    SecondMaximum();
    void operator()(int next);
    int operator()() const;
  private:
    Maximum first_;
    Maximum second_;
    bool has_first_;
  };

  struct DivisibleCount
  {
    DivisibleCount();
    void operator()(int next);
    size_t operator()() const;
  private:
    size_t count_;
    int last_number_;
    bool has_pair_;
  };
}

kotyurgina::Maximum::Maximum():
  value_(std::numeric_limits< int >::min()),
  has_value_(false)
{}

void kotyurgina::Maximum::operator()(int next)
{
  if (next > value_) {
    value_ = next;
  }
  has_value_ = true;
}

int kotyurgina::Maximum::operator()() const
{
  if (!has_value_) {
    throw std::logic_error("Not enough elements");
  }
  return value_;
}

kotyurgina::SecondMaximum::SecondMaximum():
  first_(),
  second_(),
  has_first_(false)
{}

void kotyurgina::SecondMaximum::operator()(int next)
{
  if (has_first_) {
    if (next > first_()) {
      second_(first_());
    } else {
      second_(next);
    }
  }
  first_(next);
  has_first_ = true;
}

int kotyurgina::SecondMaximum::operator()() const
{
  return second_();
}

kotyurgina::DivisibleCount::DivisibleCount():
  count_(0),
  last_number_(0),
  has_pair_(false)
{}

void kotyurgina::DivisibleCount::operator()(int next)
{
  if (last_number_ != 0) {
    has_pair_ = true;
    if (last_number_ == -1 || next % last_number_ == 0) {
      if (count_ == std::numeric_limits< size_t >::max()) {
        throw std::overflow_error("Sequence is too long");
      }
      count_++;
    }
  }
  last_number_ = next;
}

size_t kotyurgina::DivisibleCount::operator()() const
{
  if (!has_pair_) {
    throw std::logic_error("Not enough elements");
  }
  return count_;
}

int main()
{
  kotyurgina::SecondMaximum second_max;
  kotyurgina::DivisibleCount div_count;

  int number = 0;
  bool div_overflow = false;

  while ((std::cin >> number) && number != 0) {
    second_max(number);

    if (!div_overflow) {
      try {
        div_count(number);
      } catch (const std::overflow_error &) {
        div_overflow = true;
      }
    }
  }

  if (!std::cin) {
    std::cerr << "Invalid input\n";
    return 1;
  }

  int code = 0;

  try {
    std::cout << second_max() << "\n";
  } catch (const std::logic_error & e) {
    std::cerr << e.what() << "\n";
    code = 2;
  }

  if (div_overflow) {
    std::cerr << "Sequence is too long\n";
    return 2;
  }

  try {
    std::cout << div_count() << "\n";
  } catch (const std::logic_error & e) {
    std::cerr << e.what() << "\n";
    code = 2;
  }

  return code;
}
