#include <iostream>
#include <cstdlib>
#include "shape-utils.hpp"
#include "../P6/composite-shape.hpp"

namespace tretyakov
{
  void printShapes(Shape** shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      if (!shapes[i])
      {
        std::cout << "Shape" << i << ": nullptr\n";
        continue;
      }
      const rectangle_t rect = shapes[i]->getFrameRect();
      std::cout << "Shape" << i << ": \n";
      std::cout << "Area: " << shapes[i]->getArea() << "\n";
      std::cout << "Frame Rectangle: width = " << rect.width << "\n";
      std::cout << "Frame Rectangle: height = " << rect.height << "\n";
      std::cout << "Frame Rectangle: center = " << rect.pos.x << " " << rect.pos.y << "\n";
    }
  }

  void scaleAll(Shape **shapes, size_t count, const point_t &center, double k)
  {
    for (size_t i = 0; i < count; ++i)
    {
      if (!shapes[i])
      {
        continue;
      }
      const point_t old_center = shapes[i]->getCenter();
      shapes[i]->move(center);
      shapes[i]->scale(k);
      shapes[i]->move(old_center);
    }
  }

  double getTotalArea(Shape** shapes, size_t count)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      if (shapes[i])
      {
        total_area += shapes[i]->getArea();
      }
    }
    return total_area;
  }

  void deleteShapes(tretyakov::Shape** const shapes, size_t count)
  {
    if (!shapes)
    {
      return;
    }
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    free(shapes);
  }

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
      double area = shapes.get(i).getArea();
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
        rectangle_t current = shapes.get(i).getFrameRect();
        double min_x = std::min(all.pos.x - all.width / 2.0, current.pos.x - current.width / 2.0);
        double max_x = std::max(all.pos.x + all.width / 2.0, current.pos.x + current.width / 2.0);
        double min_y = std::min(all.pos.y - all.height / 2.0, current.pos.y - current.height / 2.0);
        double max_y = std::max(all.pos.y + all.height / 2.0, current.pos.y + current.height / 2.0);
        all.width = max_x - min_x;
        all.height = max_y - min_y;
        all.pos.x = (min_x + max_x) / 2.0;
        all.pos.y = (min_y + max_y) / 2.0;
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
