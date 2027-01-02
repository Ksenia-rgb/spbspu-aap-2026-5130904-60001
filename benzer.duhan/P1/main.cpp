#include <iostream>

namespace benzer {

  void updateEqualRun(int value, int& previous, int& current_run, int& max_run, bool& has_previous)
  {
    if (!has_previous || value != previous) {
      current_run = 1;
    } else {
      ++current_run;
    }

    if (current_run > max_run) {
      max_run = current_run;
    }

    previous = value;
    has_previous = true;
  }

  void updateMonInc(int value, int previous, int& current_run, int& max_run, bool& has_previous)
  {
    if (!has_previous || value >= previous) {
      ++current_run;
    } else {
      current_run = 1;
    }

    if (current_run > max_run) {
      max_run = current_run;
    }

    has_previous = true;
  }

}

int main()
{
  int value = 0;
  int previous_equal = 0;
  int previous_mon = 0;

  int current_equal = 0;
  int max_equal = 0;

  int current_mon = 0;
  int max_mon = 0;

  bool has_previous_equal = false;
  bool has_previous_mon = false;
  bool has_terminator = false;

  while (std::cin >> value) {
    if (value == 0) {
      has_terminator = true;
      break;
    }

    benzer::updateEqualRun(value, previous_equal, current_equal, max_equal, has_previous_equal);

    benzer::updateMonInc(value, previous_mon, current_mon, max_mon, has_previous_mon);

    previous_mon = value;
  }

  if (!has_terminator) {
    std::cerr << "Input error\n";
    return 1;
  }

  std::cout << max_equal << '\n';
  std::cout << max_mon << '\n';

  return 0;
}
