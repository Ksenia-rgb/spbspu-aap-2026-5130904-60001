#include "AftMax.hpp"
#include "ISeqProperty.hpp"
#include "SubMax.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>

int main()
{
  degtyarev::SubMax sub_max;
  degtyarev::AftMax aft_max;

  const std::size_t size = 2;
  degtyarev::ISeqProperty* const props[size] = {&sub_max, &aft_max};
  const char* const names[size] = {"sub_max", "aft-max"};

  int val = 0;
  while (std::cin >> val && val != 0)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      (*props[i])(val);
    }
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: input is not a valid number\n";
    return 1;
  }

  const int short_sequence = 2;
  int code = 0;
  for (std::size_t i = 0; i < size; ++i)
  {
    try
    {
      const long long result = (*props[i])();
      std::cout << names[i] << " = " << result << '\n';
    }
    catch (const std::logic_error& e)
    {
      std::cerr << e.what() << '\n';
      code = short_sequence;
    }
  }
  return code;
}
