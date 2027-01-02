#ifndef FIND_MINIMUM_HPP
#define FIND_MINIMUM_HPP

namespace grebenshchikov
{
  class FindMinimum
  {
  public:
    FindMinimum();
    void operator()(long long value);
    long long operator()() const;

  private:
    long long min_;
  };
}

#endif
