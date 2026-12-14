#include "composite-shape.hpp"
#include <utility>

int main()
{
  parshina::CompositeShape first;
  parshina::CompositeShape copied(first);
  parshina::CompositeShape moved(std::move(copied));

  parshina::CompositeShape assigned;
  assigned = first;
  assigned = std::move(moved);

  if (!first.empty() || !assigned.empty())
  {
    return 1;
  }

  return 0;
}
