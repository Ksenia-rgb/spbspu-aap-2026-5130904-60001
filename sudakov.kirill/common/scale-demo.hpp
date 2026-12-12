#ifndef SCALE_DEMO_HPP
#define SCALE_DEMO_HPP

#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace sudakov
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr double diamond_horizontal = 6.0;
  constexpr double diamond_vertical = 4.0;
  constexpr point_t diamond_pos = {2.0, 1.0};

  void runScaleDemo(std::istream& input, std::ostream& output, Shape* const* shapes, size_t count);
}

#endif
