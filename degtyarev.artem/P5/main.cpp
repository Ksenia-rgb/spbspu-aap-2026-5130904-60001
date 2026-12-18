#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

#include "rectangle.hpp"
#include "regular.hpp"
#include "polygon.hpp"

namespace degtyarev
{
  double getTotalArea(const Shape* const* arr, size_t size)
  {
    double sum = 0;
    for (size_t i = 0; i < size; ++i)
    {
      sum += arr[i]->getArea();
    }
    return sum;
  }

  void printFrame(const rectangle_t& rect)
  {
    std::cout << rect.width << ' ' << rect.height << ' ' << rect.pos.x << ' ' << rect.pos.y;
  }

  rectangle_t getOverallFrame(const Shape* const* arr, size_t size)
  {
    rectangle_t rec = arr[0]->getFrameRect();
    double left = rec.pos.x - rec.width / 2;
    double right = rec.pos.x + rec.width / 2;
    double bottom = rec.pos.y - rec.height / 2;
    double top = rec.pos.y + rec.height / 2;

    for (size_t i = 1; i < size; ++i)
    {
      const rectangle_t temp = arr[i]->getFrameRect();

      left = std::min(left, temp.pos.x - temp.width / 2);
      right = std::max(right, temp.pos.x + temp.width / 2);
      bottom = std::min(bottom, temp.pos.y - temp.height / 2);
      top = std::max(top, temp.pos.y + temp.height / 2);
    }
    rec.height = top - bottom;
    rec.width = right - left;
    rec.pos = {left + rec.width / 2, bottom + rec.height / 2};
    return rec;
  }

  void printShapes(const Shape* const* arr, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      std::cout << arr[i]->getArea() << ' ';
      printFrame(arr[i]->getFrameRect());
      std::cout << '\n';
    }

    std::cout << getTotalArea(arr, size) << '\n';
    printFrame(getOverallFrame(arr, size));
    std::cout << '\n';
  }

  void scaleFromPoint(Shape& shape, point_t point, double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("k <= 0");
    }
    const point_t before = shape.getFrameRect().pos;
    shape.move(point);
    const point_t after = shape.getFrameRect().pos;
    const double dx = after.x - before.x;
    const double dy = after.y - before.y;
    shape.scale(k);
    shape.move(-k * dx, -k * dy);
  }

  void scaleAll(Shape* const* arr, size_t size, point_t point, double k)
  {
    for (size_t i = 0; i < size; ++i)
    {
      scaleFromPoint(*arr[i], point, k);
    }
  }
}

int main()
{
  const size_t count = 4;
  void* const memory = malloc(count * sizeof(degtyarev::Shape*));
  if (memory == nullptr)
  {
    std::cerr << "bad alloc\n";
    return 1;
  }
  degtyarev::Shape** const shapes = reinterpret_cast< degtyarev::Shape** >(memory);
  for (size_t i = 0; i < count; ++i)
  {
    shapes[i] = nullptr;
  }

  int code = 0;
  const size_t size = 3;
  const degtyarev::point_t points[size] = {{0.0, 0.0}, {6.0, 0.0}, {0.0, 3.0}};
  const degtyarev::point_t left_bottom = {1.0, 2.0};
  const degtyarev::point_t right_top = {5.0, 7.0};
  try
  {
    shapes[0] = new degtyarev::Rectangle(left_bottom, right_top);
    shapes[1] = new degtyarev::Regular({0.0, 0.0}, {1.0, 0.0}, 3);
    degtyarev::Polygon* const polygon = new degtyarev::Polygon(points, size);
    shapes[2] = polygon;
    shapes[3] = new degtyarev::Polygon(*polygon);
    degtyarev::printShapes(shapes, count);
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cin >> x >> y >> k;
    if (!std::cin)
    {
      throw std::invalid_argument("bad value");
    }
    degtyarev::scaleAll(shapes, count, {x, y}, k);
    degtyarev::printShapes(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    code = 1;
  }

  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  free(shapes);
  return code;
}
