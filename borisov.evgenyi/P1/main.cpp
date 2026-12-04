#include <iostream>

namespace borisov
{
  const int inputError = 1;
  const int shortSequence = 2;
  const int minLength = 3;

  int countSumDup()
  {
    int count = 0;
    int current = 0;
    int prev = 0;
    int prevPrev = 0;
    int length = 0;
    while ((std::cin >> current) && (current != 0))
    {
      ++length;
      if ((length >= minLength) && (current == prev + prevPrev))
      {
        ++count;
      }
      prevPrev = prev;
      prev = current;
    }
    if (!std::cin)
    {
      return inputError;
    }
    if (length < minLength)
    {
      return shortSequence;
    }
    std::cout << count << "\n";
    return 0;
  }
}

int main()
{
  const int status = borisov::countSumDup();
  if (status == borisov::inputError)
  {
    std::cerr << "input error\n";
  }
  if (status == borisov::shortSequence)
  {
    std::cerr << "sequence is too short\n";
  }
  return status;
}
