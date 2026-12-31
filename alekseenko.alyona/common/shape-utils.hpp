#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <ostream>

#include <base-types.hpp>
#include <shape.hpp>

namespace alekseenko {
  void scaleAbout(Shape & shape, const point_t & point, double factor);
  std::ostream & printFrame(std::ostream & output, const rectangle_t & frame);
  std::ostream & printShape(std::ostream & output, const Shape & shape);
}

#endif
