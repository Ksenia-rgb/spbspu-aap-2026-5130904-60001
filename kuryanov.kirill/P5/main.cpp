#include <algorithm>
#include <iostream>
#include <cstddef>
#include "base-types.hpp"
#include "bubble.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace kuryanov
{
  void scaleShapes(Shape* const* const shapes, size_t count, point_t scale_center, double ratio)
  {
    for (size_t i = 0; i < count; ++i)
    {
      Shape& shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      const point_t target = {
          scale_center.x + (before.x - scale_center.x) * ratio, scale_center.y + (before.y - scale_center.y) * ratio};

      shape.scale(ratio);
      const point_t after = shape.getFrameRect().pos;
      shape.move(target.x - after.x, target.y - after.y);
    }
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y;
  }

  rectangle_t getOverallFrame(const Shape* const* const shapes, size_t count)
  {
    constexpr double half = 0.5;
    const rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width * half;
    double max_x = first_frame.pos.x + first_frame.width * half;
    double min_y = first_frame.pos.y - first_frame.height * half;
    double max_y = first_frame.pos.y + first_frame.height * half;
    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width * half);
      max_x = std::max(max_x, frame.pos.x + frame.width * half);
      min_y = std::min(min_y, frame.pos.y - frame.height * half);
      max_y = std::max(max_y, frame.pos.y + frame.height * half);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return {width, height, {min_x + width * half, min_y + height * half}};
  }

  void printShapes(const Shape* const* const shapes, size_t count)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << area << ' ';
      printFrame(shapes[i]->getFrameRect());
      std::cout << '\n';
    }

    std::cout << total_area << '\n';
    printFrame(getOverallFrame(shapes, count));
    std::cout << '\n';
  }
}

int main()
{
  constexpr double rectangle_width = 4.0;
  constexpr double rectangle_height = 2.0;
  constexpr kuryanov::point_t rectangle_center{0.0, 0.0};
  kuryanov::Rectangle rectangle(rectangle_width, rectangle_height, rectangle_center);

  constexpr kuryanov::point_t circle_center{5.0, 0.0};
  constexpr double bubble_radius = 2.0;
  constexpr kuryanov::point_t bubble_center{6.0, 0.0};
  kuryanov::Bubble bubble(circle_center, bubble_radius, bubble_center);

  constexpr kuryanov::point_t concave_a{0.0, 3.0};
  constexpr kuryanov::point_t concave_b{4.0, 3.0};
  constexpr kuryanov::point_t concave_center{1.0, 4.0};
  constexpr kuryanov::point_t concave_d{0.0, 7.0};
  kuryanov::Concave concave(concave_a, concave_b, concave_center, concave_d);

  constexpr size_t count = 3;
  kuryanov::Shape** const shapes = static_cast< kuryanov::Shape** >(std::malloc(count * sizeof(kuryanov::Shape*)));
  if (shapes == nullptr)
  {
    std::cerr << "Could not allocate the shape array\n";
    return 2;
  }

  constexpr size_t concave_index = 2;
  shapes[0] = &rectangle;
  shapes[1] = &bubble;
  shapes[concave_index] = &concave;
  kuryanov::printShapes(shapes, count);

  kuryanov::point_t scale_center{};
  double ratio = 0.0;
  if (!(std::cin >> scale_center.x >> scale_center.y >> ratio) || ratio < 0)
  {
    std::cerr << "Invalid scaling parameters\n";
    std::free(shapes);
    return 1;
  }

  kuryanov::scaleShapes(shapes, count, scale_center, ratio);
  kuryanov::printShapes(shapes, count);
  std::free(shapes);
  return 0;
}
