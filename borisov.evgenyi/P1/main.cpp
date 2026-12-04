#include <iostream>

namespace borisov
{
  const int input_error = 1;
  const int short_sequence = 2;
  const int min_length = 3;

  int countSumDup()
  {
    int count = 0;
    int current = 0;
    int prev = 0;
    int prev_prev = 0;
    int length = 0;
    while ((std::cin >> current) && (current != 0))
    {
      ++length;
      if ((length >= min_length) && (current == prev + prev_prev))
      {
        ++count;
      }
      prev_prev = prev;
      prev = current;
    }
    if (!std::cin)
    {
      return input_error;
    }
    if (length < min_length)
    {
      return short_sequence;
    }
    std::cout << count << "\n";
    return 0;
  }
}

int main()
{
  const int status = borisov::countSumDup();
  if (status == borisov::input_error)
  {
    std::cerr << "input error\n";
  }
  if (status == borisov::short_sequence)
  {
    std::cerr << "sequence is too short\n";
  }
  return status;
}
