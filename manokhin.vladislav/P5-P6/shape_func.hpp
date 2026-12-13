#include "shape.hpp"
#include "composite-figure.hpp"
#ifndef SHAPE_FUNC_HPP
#define SHAPE_FUNC_HPP

namespace manokhin {
  void deleteShapes(Shape *arr[], size_t const size);
  void isotropScale(Shape *arr[], size_t const size, point_t const p, double const k);
  void isotropScale(const CompositeFigure &figure, point_t const p, const double k);
  std::ostream & print(std::ostream & out, const Shape * const arr[], std::size_t size);
  std::ostream & print(std::ostream & out, const CompositeFigure & figure);
}
#endif