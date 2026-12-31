#include <iostream>
#include <cstddef>
#include <exception>
#include "seq-property.hpp"
#include "pth-trp.hpp"
#include "div-rem.hpp"

int main()
{
  constexpr int invalid_input_code = 1;
  constexpr int internal_error_code = 2;

  nosov::PthTrp triples;
  nosov::DivRem divisible;
  nosov::ISeqProperty& pth = triples;
  nosov::ISeqProperty& div = divisible;

  int rd = 0;
  while ((std::cin >> rd) && (rd != 0))
  {
    pth(rd);
    div(rd);
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: input is not a valid number\n";
    return invalid_input_code;
  }

  int result = 0;
  try
  {
    const std::size_t triples_count = pth();
    std::cout << "pth-trp = " << triples_count << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    result = internal_error_code;
  }

  try
  {
    const std::size_t divisible_count = div();
    std::cout << "div-rem = " << divisible_count << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    result = internal_error_code;
  }

  return result;
}
