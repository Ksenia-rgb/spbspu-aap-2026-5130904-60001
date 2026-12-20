#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace grebenshchikov
{
  struct ISeqProperty
  {
    virtual ~ISeqProperty() = default;
    virtual void operator()(long long value) = 0;
    virtual long long operator()() const = 0;
  };

  class FindMaximum
  {
  public:
    FindMaximum();
    void operator()(long long value);
    long long operator()() const;

  private:
    long long max_;
  };

  class FindMinimum
  {
  public:
    FindMinimum();
    void operator()(long long value);
    long long operator()() const;

  private:
    long long min_;
  };

  class FindSubMax: public ISeqProperty
  {
  public:
    FindSubMax();
    void operator()(long long value) override;
    long long operator()() const override;

  private:
    FindMaximum max_;
    long long sub_max_;
    size_t count_;
  };

  class CountMin: public ISeqProperty
  {
  public:
    CountMin();
    void operator()(long long value) override;
    long long operator()() const override;

  private:
    FindMinimum min_;
    long long count_;
  };
}

grebenshchikov::FindMaximum::FindMaximum():
  max_(std::numeric_limits< long long >::min())
{}

void grebenshchikov::FindMaximum::operator()(long long value)
{
  if (value > max_)
  {
    max_ = value;
  }
}

long long grebenshchikov::FindMaximum::operator()() const
{
  return max_;
}

grebenshchikov::FindMinimum::FindMinimum():
  min_(std::numeric_limits< long long >::max())
{}

void grebenshchikov::FindMinimum::operator()(long long value)
{
  if (value < min_)
  {
    min_ = value;
  }
}

long long grebenshchikov::FindMinimum::operator()() const
{
  return min_;
}

grebenshchikov::FindSubMax::FindSubMax():
  sub_max_(std::numeric_limits< long long >::min()),
  count_(0)
{}

void grebenshchikov::FindSubMax::operator()(long long value)
{
  if (value >= max_())
  {
    sub_max_ = max_();
  }
  else if (value > sub_max_)
  {
    sub_max_ = value;
  }
  max_(value);
  ++count_;
}

long long grebenshchikov::FindSubMax::operator()() const
{
  constexpr size_t min_length = 2;
  if (count_ < min_length)
  {
    throw std::logic_error("Sequence too short");
  }
  return sub_max_;
}

grebenshchikov::CountMin::CountMin():
  count_(0)
{}

void grebenshchikov::CountMin::operator()(long long value)
{
  if (value < min_())
  {
    count_ = 1;
  }
  else if (value == min_())
  {
    ++count_;
  }
  min_(value);
}

long long grebenshchikov::CountMin::operator()() const
{
  return count_;
}

int main()
{
  constexpr int invalid_input_code = 1;
  constexpr int calculation_error_code = 2;
  constexpr size_t count = 2;

  grebenshchikov::FindSubMax sub_max;
  grebenshchikov::CountMin cnt_min;

  grebenshchikov::ISeqProperty *const properties[count] = {&sub_max, &cnt_min};

  long long value = 0;
  while (std::cin >> value && value != 0)
  {
    for (size_t i = 0; i < count; ++i)
    {
      (*properties[i])(value);
    }
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: input is not a valid sequence of integers\n";
    return invalid_input_code;
  }

  int exit_code = 0;

  for (size_t i = 0; i < count; ++i)
  {
    try
    {
      std::cout << (*properties[i])() << '\n';
    }
    catch (const std::logic_error &)
    {
      std::cerr << "Error: sequence too short for SUB-MAX\n";
      exit_code = calculation_error_code;
    }
  }
  return exit_code;
}
