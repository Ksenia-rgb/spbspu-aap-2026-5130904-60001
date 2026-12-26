#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "count-min.hpp"
#include "find-sub-max.hpp"
#include "i-seq-property.hpp"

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
