#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include <base-types.hpp>
#include <rectangle.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>
#include <square.hpp>
#include <triangle.hpp>

namespace alekseenko {
  const int input_error = 1;
  const int internal_error = 2;
  const std::size_t shape_count = 3;
  const double half = 0.5;

  double getTotalArea(const Shape * const * shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrame(const Shape * const * shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - (first.width * half);
    double max_x = first.pos.x + (first.width * half);
    double min_y = first.pos.y - (first.height * half);
    double max_y = first.pos.y + (first.height * half);
    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - (frame.width * half));
      max_x = std::max(max_x, frame.pos.x + (frame.width * half));
      min_y = std::min(min_y, frame.pos.y - (frame.height * half));
      max_y = std::max(max_y, frame.pos.y + (frame.height * half));
    }
    const point_t center = {(min_x + max_x) * half, (min_y + max_y) * half};
    return {max_x - min_x, max_y - min_y, center};
  }

  std::ostream & printAll(std::ostream & output, const Shape * const * shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      output << "shape #" << i << "\n";
      printShape(output, *shapes[i]);
    }
    output << "total area: " << getTotalArea(shapes, count) << "\n";
    output << "total ";
    return printFrame(output, getTotalFrame(shapes, count));
  }
}

int main()
{
  try {
    const alekseenko::point_t rectangle_center = {1.0, 2.0};
    const double rectangle_width = 4.0;
    const double rectangle_height = 3.0;
    const alekseenko::point_t square_center = {-3.0, 0.5};
    const double square_side = 2.0;
    const alekseenko::point_t triangle_first = {0.0, 0.0};
    const alekseenko::point_t triangle_second = {4.0, 0.0};
    const alekseenko::point_t triangle_third = {0.0, 3.0};

    alekseenko::Rectangle rectangle(rectangle_center, rectangle_width, rectangle_height);
    alekseenko::Square square(square_center, square_side);
    alekseenko::Triangle triangle(triangle_first, triangle_second, triangle_third);
    alekseenko::Shape * shapes[alekseenko::shape_count] = {&rectangle, &square, &triangle};

    alekseenko::point_t scale_center = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scale center (x y) and factor: ";
    std::cin >> scale_center.x >> scale_center.y >> factor;
    if (!std::cin) {
      std::cerr << "Error: expected two coordinates and a factor\n";
      return alekseenko::input_error;
    }
    if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive\n";
      return alekseenko::input_error;
    }

    std::cout << "\nbefore scaling:\n";
    alekseenko::printAll(std::cout, shapes, alekseenko::shape_count);
    for (alekseenko::Shape * shape: shapes) {
      alekseenko::scaleAbout(*shape, scale_center, factor);
    }
    std::cout << "\nafter scaling:\n";
    alekseenko::printAll(std::cout, shapes, alekseenko::shape_count);
  } catch (const std::exception & error) {
    std::cerr << "Error: " << error.what() << "\n";
    return alekseenko::internal_error;
  }
  return 0;
}
