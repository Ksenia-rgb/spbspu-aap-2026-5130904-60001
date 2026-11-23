#include <iostream>

int main()
{
  int max = 0;
  bool has_max = false;
  int sub_max = 0;
  bool has_sub_max = false;
  size_t cnt = 0;

  int val = 0;
  while (std::cin >> val && val != 0)
  {
    if (!has_max || max < val)
    {
      if (has_max)
      {
        sub_max = max;
        has_sub_max = true;
      }
      max = val;
      has_max = true;
      cnt = 0;
    }
    else
    {
      ++cnt;
      if (max != val && (!has_sub_max || sub_max < val))
      {
        sub_max = val;
        has_sub_max = true;
      }
    }
  }

  if (std::cin.fail())
  {
    std::cerr << "Error: input is not a valid number\n";
    return 1;
  }

  int code = 0;
  if (has_sub_max)
  {
    std::cout << "sub_max = " << sub_max << '\n';
  }
  else
  {
    std::cerr << "Sequence too short to compute sub-max\n";
    code = 2;
  }

  if (has_max)
  {
    std::cout << "aft-max = " << cnt << '\n';
  }
  else
  {
    std::cerr << "Sequence too short to compute aft-max\n";
    code = 2;
  }
  return code;
}