#include <cstddef>
#include <iostream>

namespace alekseenko {
  const int input_error = 1;
  const int calc_error = 2;
  const std::size_t single_len = 1;
  const std::size_t min_local_min_count = 2;

  struct Stats {
    std::size_t count = 0;
    int prev = 0;
    int prev_prev = 0;
    std::size_t run_len = 0;
    std::size_t max_len = 0;
    std::size_t loc_min = 0;
  };

  void updateStats(Stats & stats, int number)
  {
    if ((stats.count > 0) && (number >= stats.prev)) {
      ++stats.run_len;
    } else {
      stats.run_len = single_len;
    }
    if (stats.run_len > stats.max_len) {
      stats.max_len = stats.run_len;
    }
    const bool has_two_prev = stats.count >= min_local_min_count;
    if (has_two_prev && (stats.prev < stats.prev_prev) && (stats.prev < number)) {
      ++stats.loc_min;
    }
    stats.prev_prev = stats.prev;
    stats.prev = number;
    ++stats.count;
  }
}

int main()
{
  alekseenko::Stats stats;
  int number = 0;
  while ((std::cin >> number) && (number != 0)) {
    alekseenko::updateStats(stats, number);
  }
  if (!std::cin) {
    std::cerr << "Error: invalid input\n";
    return alekseenko::input_error;
  }
  std::cout << stats.max_len << "\n";
  if (stats.count == 0) {
    std::cerr << "Error: cannot calculate local minimums\n";
    return alekseenko::calc_error;
  }
  std::cout << stats.loc_min << "\n";
  return 0;
}
