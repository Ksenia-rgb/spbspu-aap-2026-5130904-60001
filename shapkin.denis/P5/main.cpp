#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <new>
#include "ellipse.hpp"
#include "rectangle.hpp"

namespace shapkin {
  void scaleAll(Shape * const * shapes, size_t count, const point_t & point, double factor) noexcept
  {
    for (size_t i = 0; i < count; ++i) {
      const point_t center = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      shapes[i]->scale(factor);
      shapes[i]->move((center.x - point.x) * factor, (center.y - point.y) * factor);
    }
  }

  void printFrame(const rectangle_t & frame)
  {
    std::cout << "width = " << frame.width << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << "; " << frame.pos.y << ")\n";
  }

  rectangle_t getCommonFrame(const Shape * const * shapes, size_t count) noexcept
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width / 2;
    double right = frame.pos.x + frame.width / 2;
    double bottom = frame.pos.y - frame.height / 2;
    double top = frame.pos.y + frame.height / 2;

    for (size_t i = 1; i < count; ++i) {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }

    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printShapes(const Shape * const * shapes, size_t count)
  {
    double total_area = 0.0;
    for (size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Shape " << i + 1 << ": area = " << area << ", frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area = " << total_area << '\n';
    std::cout << "Common frame: ";
    printFrame(getCommonFrame(shapes, count));
  }
}

int main()
{
  void * const rectangleMemory = std::malloc(sizeof(shapkin::Rectangle));
  void * const ellipseMemory = std::malloc(sizeof(shapkin::Ellipse));
  if (rectangleMemory == nullptr || ellipseMemory == nullptr) {
    std::cerr << "Not enough memory\n";
    std::free(rectangleMemory);
    std::free(ellipseMemory);
    return 1;
  }

  const double width = 6.0;
  const double height = 4.0;
  const double radiusX = 5.0;
  const double radiusY = 3.0;
  const shapkin::point_t rectangleCenter{1.0, 2};
  const shapkin::point_t ellipseCenter{10.0, 5.0};

  shapkin::Shape * const rectangle = new (rectangleMemory) shapkin::Rectangle(width, height, rectangleCenter);
  shapkin::Shape * const ellipse = new (ellipseMemory) shapkin::Ellipse(ellipseCenter, radiusX, radiusY);
  shapkin::Shape * const shapes[] = {rectangle, ellipse};
  const size_t count = sizeof(shapes) / sizeof(shapes[0]);

  shapkin::point_t point{0.0, 0.0};
  double factor = 0.0;
  int status = 0;

  std::cout << "Enter point (x y) and scale factor: ";
  if (!(std::cin >> point.x >> point.y >> factor)) {
    std::cerr << "Input error: numbers expected\n";
    status = 1;
  } else if (factor <= 0.0) {
    std::cerr << "Input error: factor must be positive\n";
    status = 1;
  } else {
    std::cout << "\nBefore scaling:\n";
    shapkin::printShapes(shapes, count);
    shapkin::scaleAll(shapes, count, point, factor);
    std::cout << "After scaling:\n";
    shapkin::printShapes(shapes, count);
  }

  for (size_t i = 0; i < count; ++i) {
    shapes[i]->~Shape();
  }
  std::free(rectangleMemory);
  std::free(ellipseMemory);
  return status;
}
