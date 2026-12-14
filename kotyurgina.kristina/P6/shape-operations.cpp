#include "shape-operations.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <ostream>
#include <stdexcept>
#include "../common/shape.hpp"
#include "composite-shape.hpp"

double kotyurgina::getTotalArea(const CompositeShape& shapes)
{
  double total_area = 0.0;
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    total_area += shapes.get(i).getArea();
  }
  return total_area;
}

kotyurgina::rectangle_t kotyurgina::getTotalFrameRect(const CompositeShape& shapes)
{
  if (shapes.empty())
  {
    throw std::logic_error("An empty composite has no frame rectangle");
  }
  const double half_divisor = 2.0;
  const rectangle_t first = shapes.first().getFrameRect();
  double left = first.pos.x - first.width / half_divisor;
  double right = first.pos.x + first.width / half_divisor;
  double bottom = first.pos.y - first.height / half_divisor;
  double top = first.pos.y + first.height / half_divisor;

  for (size_t i = 1; i < shapes.size(); ++i)
  {
    const rectangle_t rect = shapes.get(i).getFrameRect();
    left = std::min(left, rect.pos.x - rect.width / half_divisor);
    right = std::max(right, rect.pos.x + rect.width / half_divisor);
    bottom = std::min(bottom, rect.pos.y - rect.height / half_divisor);
    top = std::max(top, rect.pos.y + rect.height / half_divisor);
  }
  return {right - left, top - bottom, {(left + right) / half_divisor, (bottom + top) / half_divisor}};
}

void kotyurgina::printShapes(std::ostream& output, const CompositeShape& shapes)
{
  const rectangle_t total_rect = getTotalFrameRect(shapes);
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape& shape = shapes.get(i);
    const rectangle_t rect = shape.getFrameRect();
    output << "Shape " << i + 1 << '\n';
    output << "Area: " << shape.getArea() << '\n';
    output << "Frame rectangle: ";
    output << rect.width << ' ' << rect.height << ' ';
    output << rect.pos.x << ' ' << rect.pos.y << '\n';
  }
  output << "Total area: " << getTotalArea(shapes) << '\n';
  output << "Total frame rectangle: ";
  output << total_rect.width << ' ' << total_rect.height << ' ';
  output << total_rect.pos.x << ' ' << total_rect.pos.y << '\n';
}

void kotyurgina::scaleShapes(CompositeShape& shapes, const point_t& pos, double factor)
{
  const double max_factor = std::numeric_limits< double >::max();
  if (!(factor > 0) || (factor > max_factor))
  {
    throw std::invalid_argument("Invalid scaling parameters");
  }
  CompositeShape scaled(shapes);
  for (size_t i = 0; i < scaled.size(); ++i)
  {
    Shape& shape = scaled.get(i);
    const point_t before = shape.getFrameRect().pos;
    shape.scale(factor);
    const point_t after = shape.getFrameRect().pos;
    const double new_x = pos.x + (before.x - pos.x) * factor;
    const double new_y = pos.y + (before.y - pos.y) * factor;
    shape.move(new_x - after.x, new_y - after.y);
  }
  shapes.swap(scaled);
}
