#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "rectangle.hpp"
#include "triangle.hpp"
#include "concave.hpp"

int main()
{
  using namespace efremenko;

  Shape *shapes[3] = {};
  try
  {
    shapes[0] = new Rectangle(4.0, 2.0, {2.0, 1.0});
    shapes[1] = new Triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
    shapes[2] = new Concave({0.0, 0.0}, {3.0, 0.0}, {1.0, 1.0}, {0.0, 3.0});
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error creating shapes: " << e.what() << "\n";
    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "Before scaling:\n";
  for (int i = 0; i < 3; ++i)
  {
    printShapeInfo(shapes[i]);
  }
  printOverallInfo(shapes, 3);

  point_t scale_point = {};
  double k = 0.0;
  std::cout << "Enter scaling point (x y) and coefficient (k): ";
  
  if (!(std::cin >> scale_point.x >> scale_point.y >> k))
  {
    std::cerr << "Invalid input parameters\n";
    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }
  
  if (k <= 0.0)
  {
    std::cerr << "Scale coefficient must be positive\n";
    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  scaleAll(shapes, 3, scale_point, k);

  std::cout << "\nAfter scaling:\n";
  for (int i = 0; i < 3; ++i)
  {
    printShapeInfo(shapes[i]);
  }
  printOverallInfo(shapes, 3);

  for (int i = 0; i < 3; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
