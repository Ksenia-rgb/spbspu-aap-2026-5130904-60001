#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include "bubble.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace kuryanov
{
  void scaleShapes(Shape* const* shapes, size_t count, point_t scale_center, double ratio)
  {
    for (size_t i = 0; i < count; ++i) {
      Shape& shape = *shapes[i];
      const point_t before = shape.getFrameRect().pos;
      const point_t target = {
        scale_center.x + (before.x - scale_center.x) * ratio,
        scale_center.y + (before.y - scale_center.y) * ratio
      };

      shape.scale(ratio);
      const point_t after = shape.getFrameRect().pos;
      shape.move(target.x - after.x, target.y - after.y);
    }
  }

  void printFrame(const rectangle_t& frame)
  {
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y;
  }

  rectangle_t getOverallFrame(const Shape* const* shapes, size_t count)
  {
    const rectangle_t firstFrame = shapes[0]->getFrameRect();
    double minX = firstFrame.pos.x - firstFrame.width / 2.0;
    double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
    double minY = firstFrame.pos.y - firstFrame.height / 2.0;
    double maxY = firstFrame.pos.y + firstFrame.height / 2.0;
    for (size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }

    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {minX + width / 2.0, minY + height / 2.0}};
  }

  void printShapes(const Shape* const* shapes, size_t count)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      totalArea += area;
      std::cout << area << ' ';
      printFrame(shapes[i]->getFrameRect());
      std::cout << '\n';
    }

    std::cout << totalArea << '\n';
    printFrame(getOverallFrame(shapes, count));
    std::cout << '\n';
  }
}

int main()
{
  kuryanov::Rectangle rectangle(4.0, 2.0, {0.0, 0.0});
  kuryanov::Bubble bubble({5.0, 0.0}, 2.0, {6.0, 0.0});
  kuryanov::Concave concave({0.0, 3.0}, {4.0, 3.0}, {1.0, 4.0}, {0.0, 7.0});

  const size_t count = 3;
  kuryanov::Shape** const shapes =
    static_cast< kuryanov::Shape** >(std::malloc(count * sizeof(kuryanov::Shape*)));
  if (shapes == nullptr) {
    std::cerr << "Could not allocate the shape array\n";
    return 1;
  }

  shapes[0] = &rectangle;
  shapes[1] = &bubble;
  shapes[2] = &concave;
  kuryanov::printShapes(shapes, count);

  kuryanov::point_t scale_center{};
  double ratio = 0.0;
  if (!(std::cin >> scale_center.x >> scale_center.y >> ratio) || ratio < 0) {
    std::cerr << "Invalid scaling parameters\n";
    std::free(shapes);
    return 1;
  }

  kuryanov::scaleShapes(shapes, count, scale_center, ratio);
  kuryanov::printShapes(shapes, count);
  std::free(shapes);
  return 0;
}
