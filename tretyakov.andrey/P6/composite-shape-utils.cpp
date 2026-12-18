#include <iostream>
#include "composite-shape-utils.hpp"
#include "../common/shape.hpp"

namespace tretyakov
{
  constexpr double two = 2;
  void printFrame(const rectangle_t& rect)
  {
    std::cout << "{" << rect.width << ", " << rect.height << "} ";
    std::cout << "(" << rect.pos.x << ", " << rect.pos.y << ")";
  }

  void printComposite(const CompositeShape& shapes)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.get(i).getArea();
      total_area += area;
      std::cout << "Shape " << i << ":\n";
      std::cout << "Area: " << area << "\n";
      std::cout << "Frame Rectangle: ";
      printFrame(shapes.get(i).getFrameRect());
      std::cout << "\n";
    }
    std::cout << "Total Area: " << total_area << "\n";
    if (shapes.size() > 0)
    {
      rectangle_t all = shapes.get(0).getFrameRect();
      for (size_t i = 1; i < shapes.size(); ++i)
      {
        const rectangle_t current = shapes.get(i).getFrameRect();
        const double min_x = std::min(all.pos.x - all.width / two, current.pos.x - current.width / two);
        const double max_x = std::max(all.pos.x + all.width / two, current.pos.x + current.width / two);
        const double min_y = std::min(all.pos.y - all.height / two, current.pos.y - current.height / two);
        const double max_y = std::max(all.pos.y + all.height / two, current.pos.y + current.height / two);
        all.width = max_x - min_x;
        all.height = max_y - min_y;
        all.pos.x = (min_x + max_x) / two;
        all.pos.y = (min_y + max_y) / two;
      }
      printFrame(all);
      std::cout << "\n";
    }
  }

  void scaleComposite(CompositeShape& shapes, const point_t& center, double k)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const point_t old_center = shapes.get(i).getCenter();
      shapes.get(i).move(center);
      shapes.get(i).scale(k);
      shapes.get(i).move(old_center);
    }
  }
}
