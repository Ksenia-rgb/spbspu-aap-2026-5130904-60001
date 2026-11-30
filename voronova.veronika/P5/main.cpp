#include <algorithm>
#include <cstddef>
#include <iostream>

#include "diamond.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "triangle.hpp"

namespace voronova {

  static void printFrame(const rectangle_t &frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  static rectangle_t getTotalFrame(Shape **shapes, std::size_t size)
  {
    rectangle_t first = shapes[0]->getFrameRect();

    double minX = shapes[0]->getFrameRect().pos.x - shapes[0]->getFrameRect().width / 2;
    double maxX = shapes[0]->getFrameRect().pos.x + shapes[0]->getFrameRect().width / 2;
    double minY = shapes[0]->getFrameRect().pos.y - shapes[0]->getFrameRect().height / 2;
    double maxY = shapes[0]->getFrameRect().pos.y + shapes[0]->getFrameRect().height / 2;

    for (size_t i = 1; i < size; ++i) {
      rectangle_t frame = shapes[i]->getFrameRect();

      minX = std::min(minX, frame.pos.x - frame.width / 2);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2);
      minY = std::min(minY, frame.pos.y - frame.height / 2);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2);
    }

    point_t pos = {(minX + maxX) / 2, (minY + maxY) / 2};

    return {maxX - minX, maxY - minY, pos};
  }

  static void printShapes(Shape **shapes, std::size_t size)
  {
    double totalArea = 0;

    for (size_t i = 0; i < size; ++i) {
      double area = shapes[i]->getArea();
      totalArea += area;

      std::cout << "shape " << i << ": area = " << area << "; frame: ";
      printFrame(shapes[i]->getFrameRect());
    }

    std::cout << "total area = " << totalArea << "\n";
    std::cout << "total frame: ";
    printFrame(getTotalFrame(shapes, size));
  }

  static void scaleShapes(Shape **shapes, std::size_t size,
      const point_t &point, double k)
  {
    for (size_t i = 0; i < size; ++i) {
      point_t before = shapes[i]->getFrameRect().pos;

      shapes[i]->move(point);

      point_t after = shapes[i]->getFrameRect().pos;

      shapes[i]->scale(k);

      shapes[i]->move((before.x - after.x) * k, (before.y - after.y) * k);
    }
  }
}

int main()
{
  using namespace voronova;

  const size_t shapesCount = 3;

  Shape *shapes[shapesCount] = {
    new Rectangle(point_t{0, 0}, 4, 3),
    new Triangle(point_t{0, 0}, point_t{6, 0}, point_t{0, 3}),
    new Diamond(point_t{5, 5}, 6, 4)
  };

  point_t point = {0, 0};
  double k = 0;

  std::cin >> point.x >> point.y >> k;

  std::cout << "Before scaling:\n";
  printShapes(shapes, shapesCount);

  if (!std::cin) {
    std::cerr << "Error: invalid input\n";
    for (std::size_t i = 0; i < shapesCount; ++i) {
      delete shapes[i];
    }
    return 1;
  }

  if (k <= 0) {
    std::cerr << "Error: scale coefficient must be positive\n";
    for (size_t i = 0; i < shapesCount; ++i) {
      delete shapes[i];
    }
    return 1;
  }

  scaleShapes(shapes, shapesCount, point, k);

  std::cout << "After scaling:\n";
  printShapes(shapes, shapesCount);

  for (size_t i = 0; i < shapesCount; ++i) {
    delete shapes[i];
  }

  return 0;
}

