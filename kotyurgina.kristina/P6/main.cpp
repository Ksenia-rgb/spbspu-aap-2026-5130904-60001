#include <iostream>
#include <stdexcept>
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "composite-shape.hpp"
#include "shape-operations.hpp"

int main()
{
  try
  {
    const double rect_width = 4.0;
    const double rect_height = 6.0;
    const kotyurgina::point_t rect_pos = {0.0, 0.0};
    const double outer_radius = 3.0;
    const double inner_radius = 1.0;
    const kotyurgina::point_t ring_pos = {5.0, 5.0};
    const double bubble_radius = 2.0;
    const kotyurgina::point_t circle_center = {2.0, 2.0};
    const kotyurgina::point_t bubble_pos = {3.0, 2.0};

    const kotyurgina::Rectangle rectangle(rect_pos, rect_width, rect_height);
    const kotyurgina::Ring ring(ring_pos, outer_radius, inner_radius);
    const kotyurgina::Bubble bubble(circle_center, bubble_pos, bubble_radius);
    kotyurgina::CompositeShape shapes;
    shapes.append(rectangle);
    shapes.append(ring);
    shapes.append(bubble);

    std::cout << "Before scaling:\n";
    kotyurgina::printShapes(std::cout, shapes);
    kotyurgina::point_t pos = {0.0, 0.0};
    double factor = 0.0;
    if (!(std::cin >> pos.x >> pos.y >> factor))
    {
      std::cerr << "Invalid input\n";
      return 1;
    }
    kotyurgina::scaleShapes(shapes, pos, factor);
    std::cout << "\nAfter scaling:\n";
    kotyurgina::printShapes(std::cout, shapes);
    if (!std::cout)
    {
      std::cerr << "Output error\n";
      const int output_error = 2;
      return output_error;
    }
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    const int internal_error = 2;
    return internal_error;
  }
  return 0;
}
