#include <iostream>
#include <stdexcept>
#include "triangle.hpp"
#include "concave.hpp"
#include "rectangle.hpp"

namespace tretyakov
{
  void printShapeInfo(tretyakov::Shape *shape, const char *name)
  {
    const tretyakov::rectangle_t rect = shape->getFrameRect();
    std::cout << name << "\n";
    std::cout << "Area: " << shape->getArea() << "\n";
    std::cout << "Frame Rectangle: Width = " << rect.width << "\n";
    std::cout << "Frame Rectangle: Height = " << rect.height << "\n";
    std::cout << "Frame Rectangle: Center = " << rect.pos.x << " " << rect.pos.y << "\n";
  }

  void deleteShapes(tretyakov::Shape **const shapes, size_t n)
  {
    for (size_t i = 0; i < n; ++i)
    {
      delete shapes[i];
    }
    free(shapes);
  }
}

int main()
{
  constexpr int five = 5;
  const size_t n = 3;
  tretyakov::Shape **const shapes = reinterpret_cast< tretyakov::Shape ** >(malloc(n * sizeof(tretyakov::Shape *)));
  if (!shapes)
  {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }
  for (size_t i = 0; i < n; ++i)
  {
    shapes[i] = nullptr;
  }
  try
  {
    shapes[0] = new tretyakov::Triangle({0, 0}, {4, 0}, {0, 3});
    shapes[1] = new tretyakov::Concave({0, 0}, {4, 0}, {2, 1}, {2, 4});
    shapes[2] = new tretyakov::Rectangle({4, 2, {five, five}});
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error while creating shapes" << e.what() << "\n";
    tretyakov::deleteShapes(shapes, n);
    return 1;
  }
  try
  {
    std::cout << "\n";
    tretyakov::printShapeInfo(shapes[0], "Triangle");
    tretyakov::printShapeInfo(shapes[1], "Concave");
    tretyakov::printShapeInfo(shapes[2], "Rectangle");

    double px = 0;
    double py = 0;
    double k = 0;
    std::cout << "Enter scale center(x, y): \n";
    if (!(std::cin >> px >> py))
    {
      std::cerr << "Error: invalid input for center\n";
      tretyakov::deleteShapes(shapes, n);
      return 1;
    }
    std::cout << "Enter scale coef: \n";
    if (!(std::cin >> k))
    {
      std::cerr << "Invalid inpur for coef\n";
      tretyakov::deleteShapes(shapes, n);
      return 1;
    }
    if (k <= 0)
    {
      std::cerr << "Coef must be positive\n";
      tretyakov::deleteShapes(shapes, n);
      return 1;
    }
    for (size_t i = 0; i < n; ++i)
    {
      const tretyakov::point_t old_center = shapes[i]->getFrameRect().pos;
      shapes[i]->move({px, py});
      shapes[i]->scale(k);
      shapes[i]->move(old_center);
    }
    std::cout << "After scailing\n";
    tretyakov::printShapeInfo(shapes[0], "Triangle");
    tretyakov::printShapeInfo(shapes[1], "Concave");
    tretyakov::printShapeInfo(shapes[2], "Rectangle");

    double total_area = 0;
    for (size_t i = 0; i < n; ++i)
    {
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total area of all shapes: " << total_area << "\n";
  }
  catch (const std::exception &e)
  {
    std::cerr << "Exception: " << e.what() << "\n";
    tretyakov::deleteShapes(shapes, n);
    return 1;
  }
  tretyakov::deleteShapes(shapes, n);
  return 0;
}
