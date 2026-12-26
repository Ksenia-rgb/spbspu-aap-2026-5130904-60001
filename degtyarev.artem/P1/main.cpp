#include "AftMax.hpp"
#include "SubMax.hpp"

#include <cstddef>
#include <stdexcept>
#include <iostream>

int main()
{
  degtyarev::SubMax sub_max;
  degtyarev::AftMax aft_max;

  int val = 0;
  while (std::cin >> val && val != 0)
  {
    sub_max(val);
    aft_max(val);
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: input is not a valid number\n";
    return 1;
  }

  const int short_sequence = 2;
  int code = 0;
  try
  {
    const int result = sub_max();
    std::cout << "sub_max = " << result << '\n';
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << '\n';
    code = short_sequence;
  }

  try
  {
    const std::size_t result = aft_max();
    std::cout << "aft-max = " << result << '\n';
  }
  catch (const std::logic_error& e)
  {
    std::cerr << e.what() << '\n';
    code = short_sequence;
  }
  return code;
}
