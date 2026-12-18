#include <iostream>
#include <limits>
#include <cstddef>
#include <stdexcept>

namespace kotyurgina {
  struct SeqResult {
    bool is_count;
    int max_value;
    size_t count_value;
  };

  struct ISeqProperty {
    SeqResult operator()() const;
    void operator()(int i);
    virtual ~ISeqProperty() = default;
  private:
    virtual SeqResult result() const = 0;
    virtual void next(int i) = 0;
  };

  struct Maximum {
    Maximum();
    void operator()(int next);
    int operator()() const;
  private:
    int value_;
    bool has_value_;
  };

  struct SecondMaximum: public ISeqProperty {
    SecondMaximum();
  private:
    Maximum first_;
    Maximum second_;
    bool has_first_;
    void next(int number) override;
    SeqResult result() const override;
  };

  struct DivisibleCount: public ISeqProperty {
    DivisibleCount();
  private:
    size_t count_;
    int last_number_;
    bool has_pair_;
    void next(int number) override;
    SeqResult result() const override;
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

void kotyurgina::SecondMaximum::next(int number)
{
  if (has_first_) {
    if (number > first_()) {
      second_(first_());
    } else {
      second_(number);
    }
  }
  first_(number);
  has_first_ = true;
}

kotyurgina::SeqResult kotyurgina::SecondMaximum::result() const
{
  return {false, second_(), 0};
}

kotyurgina::DivisibleCount::DivisibleCount():
  count_(0),
  last_number_(0),
  has_pair_(false)
{}

void kotyurgina::DivisibleCount::next(int number)
{
  if (last_number_ != 0) {
    has_pair_ = true;
    if (last_number_ == -1 || number % last_number_ == 0) {
      if (count_ == std::numeric_limits< size_t >::max()) {
        throw std::overflow_error("Sequence is too long");
      }
      count_++;
    }
  }
  last_number_ = number;
}

kotyurgina::SeqResult kotyurgina::DivisibleCount::result() const
{
  if (!has_pair_) {
    throw std::logic_error("Not enough elements");
  }
  return {true, 0, count_};
}

kotyurgina::SeqResult kotyurgina::ISeqProperty::operator()() const
{
  return result();
}

void kotyurgina::ISeqProperty::operator()(int i)
{
  next(i);
}

int main()
{
  kotyurgina::SecondMaximum second_max;
  kotyurgina::DivisibleCount div_count;

  const size_t property_count = 2;
  kotyurgina::ISeqProperty *props[property_count] = {
    &second_max, &div_count
  };

  bool overflowed[property_count] = {};
  int number = 0;

  while ((std::cin >> number) && number != 0) {
    for (size_t i = 0; i < property_count; i++) {
      if (!overflowed[i]) {
        try {
          (*props[i])(number);
        } catch (const std::overflow_error &) {
          overflowed[i] = true;
        }
      }
    }
  }

  if (!std::cin) {
    std::cerr << "Invalid input\n";
    return 1;
  }

  int code = 0;

  for (size_t i = 0; i < property_count; i++) {
    if (overflowed[i]) {
      std::cerr << "Sequence is too long\n";
      code = 2;
      continue;
    }

    try {
      const kotyurgina::SeqResult result = (*props[i])();

      if (result.is_count) {
        std::cout << result.count_value << "\n";
      } else {
        std::cout << result.max_value << "\n";
      }
    } catch (const std::logic_error &e) {
      std::cerr << e.what() << "\n";
      code = 2;
    }
  }

  return code;
}
