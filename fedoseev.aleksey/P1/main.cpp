#include <iostream>

#include "equal-sequence-counter.hpp"
#include "monotonic-sequence-counter.hpp"

int main()
{
  fedoseev::EqualSequenceCounter equal;
  fedoseev::MonotonicSequenceCounter monotonic;

  fedoseev::ISeqProperty* props[2] = {&equal, &monotonic};

  int element = 0;
  while (std::cin >> element && element != 0)
  {
    for (size_t i = 0; i < 2; ++i)
    {
      (*props[i])(element);
    }
  }

  if (!std::cin)
  {
    std::cerr << "Bad input\n";
    return 1;
  }

  std::cout << "Result EQL-SEQ: " << equal() << "\n";
  std::cout << "Result MON-INC: " << monotonic() << "\n";
}
