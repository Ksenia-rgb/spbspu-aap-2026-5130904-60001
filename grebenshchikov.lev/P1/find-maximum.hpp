#ifndef FIND_MAXIMUM_HPP
#define FIND_MAXIMUM_HPP

namespace grebenshchikov
{
  class FindMaximum
  {
  public:
    FindMaximum();
    void operator()(long long value);
    long long operator()() const;

  private:
    long long max_;
  };
}

#endif
