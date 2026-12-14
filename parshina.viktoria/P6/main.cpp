#include "composite-shape.hpp"

int main()
{
  parshina::CompositeShape composite;

  if (!composite.empty() || composite.size() != 0)
  {
    return 1;
  }

  return 0;
}
