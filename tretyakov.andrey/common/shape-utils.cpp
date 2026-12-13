#include <iostream>
#include <cstdlib>
#include "shape-utils.hpp"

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

  void printShape(const Shape& shape, const char* name)
  {
    if (name != nullptr && name[0] != '\0')
    {
      std::cout << name << ":\n";
    }
    const rectangle_t rect = shape.getFrameRect();
    std::cout << "Area: " << shape.getArea() << "\n";
    std::cout << "Frame Rectangle: width = " << rect.width << "\n";
    std::cout << "Frame Rectangle: height = " << rect.height << "\n";
    std::cout << "Frame Rectangle: center = " << rect.pos.x << " " << rect.pos.y << "\n";
  }

  void scaleShape(Shape& shape, const point_t& center, double k)
  {
    const point_t old_center = shape.getCenter();
    shape.move(center);
    shape.scale(k);
    shape.move(old_center);
  }
}
