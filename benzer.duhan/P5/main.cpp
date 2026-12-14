#include "rectangle.hpp"
#include "ellipse.hpp"
#include "rubber.hpp"

#include <iostream>
#include <iomanip>
#include <stdexcept>

namespace
{
  void scaleShapes(benzer::Shape** shapes, int count,
      const benzer::point_t& point, double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    for (int i = 0; i < count; ++i)
    {
      const benzer::rectangle_t frame = shapes[i]->getFrameRect();
      const double dx = (frame.pos.x - point.x) * (coefficient - 1.0);
      const double dy = (frame.pos.y - point.y) * (coefficient - 1.0);

      shapes[i]->move(dx, dy);
      shapes[i]->scale(coefficient);
    }
  }

  void printInfo(benzer::Shape** shapes, int count)
  {
    double totalArea = 0.0;
    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    for (int i = 0; i < count; ++i)
    {
      const benzer::rectangle_t frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (i == 0)
      {
        minX = left;
        maxX = right;
        minY = bottom;
        maxY = top;
      }
      else
      {
        if (left < minX) minX = left;
        if (right > maxX) maxX = right;
        if (bottom < minY) minY = bottom;
        if (top > maxY) maxY = top;
      }

      totalArea += shapes[i]->getArea();

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "Area: " << shapes[i]->getArea() << '\n';
      std::cout << "Frame: " << frame.width << " x "
                << frame.height << ", center ("
                << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    std::cout << "Total area: " << totalArea << '\n';
    std::cout << "Common frame: " << maxX - minX << " x "
              << maxY - minY << ", center ("
              << (minX + maxX) / 2.0 << ", "
              << (minY + maxY) / 2.0 << ")\n";
  }
}

int main()
{
  benzer::Shape* shapes[3] = {nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new benzer::Rectangle(8.0, 4.0, {2.0, 3.0});
    shapes[1] = new benzer::Ellipse(3.0, 2.0, {-4.0, 1.0});
    shapes[2] = new benzer::Rubber(5.0, 2.0, {6.0, 2.0}, {5.0, 2.0});

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printInfo(shapes, 3);

    benzer::point_t point = {};
    double coefficient = 0.0;

    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> point.x >> point.y))
    {
      throw std::invalid_argument("Invalid point");
    }

    std::cout << "Enter scale coefficient: ";
    if (!(std::cin >> coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    scaleShapes(shapes, 3, point, coefficient);

    std::cout << "\nAfter scaling:\n";
    printInfo(shapes, 3);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';

    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  for (int i = 0; i < 3; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
