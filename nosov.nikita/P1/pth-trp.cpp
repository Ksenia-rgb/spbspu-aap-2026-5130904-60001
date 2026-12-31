#include "pth-trp.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>

nosov::PthTrp::PthTrp():
  st_(0),
  nd_(0),
  count_(0),
  overflow_(false)
{}

void nosov::PthTrp::operator()(int rd)
{
  if (overflow_)
  {
    return;
  }
  if (st_ > 0 && nd_ > 0 && rd > 0)
  {
    constexpr int max_int = std::numeric_limits< int >::max();
    if (st_ > max_int / st_ || nd_ > max_int / nd_ || rd > max_int / rd)
    {
      overflow_ = true;
      return;
    }
    const int first_square = st_ * st_;
    const int second_square = nd_ * nd_;
    if (first_square > max_int - second_square)
    {
      overflow_ = true;
      return;
    }
    if (first_square + second_square == rd * rd)
    {
      ++count_;
    }
  }
  st_ = nd_;
  nd_ = rd;
}

std::size_t nosov::PthTrp::operator()() const
{
  if (overflow_)
  {
    throw std::overflow_error("Error: overflow in pth-trp");
  }
  return count_;
}
