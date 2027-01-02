#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <new>
#include <stdexcept>

#include "base-types.hpp"
#include "polygon.hpp"
#include "rectangle.hpp"
#include "regular.hpp"
#include "shape-utils.hpp"
#include "shape.hpp"

namespace
{
  std::ostream& printShapes(std::ostream& out, const degtyarev::Shape* const* arr, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      degtyarev::printShape(out, *arr[i]) << '\n';
    }
    out << degtyarev::getTotalArea(arr, size) << '\n';
    return degtyarev::printFrame(out, degtyarev::getOverallFrame(arr, size));
  }
}

int main()
{
  const size_t count = 4;
  const size_t polygon_index = 2;
  const size_t copy_index = 3;
  degtyarev::Shape** const shapes = static_cast< degtyarev::Shape** >(malloc(count * sizeof(degtyarev::Shape*)));
  if (shapes == nullptr)
  {
    std::cerr << "bad alloc\n";
    return 1;
  }

  for (size_t i = 0; i < count; ++i)
  {
    shapes[i] = nullptr;
  }

  void* memory[count] = {};
  const size_t sizes[count] = {
      sizeof(degtyarev::Rectangle), sizeof(degtyarev::Regular), sizeof(degtyarev::Polygon), sizeof(degtyarev::Polygon)};
  int code = 0;
  const size_t size = 3;
  const degtyarev::point_t points[size] = {{0.0, 0.0}, {6.0, 0.0}, {0.0, 3.0}};
  const degtyarev::point_t left_bottom = {1.0, 2.0};
  const degtyarev::point_t right_top = {5.0, 7.0};
  try
  {
    for (size_t i = 0; i < count; ++i)
    {
      memory[i] = malloc(sizes[i]);
      if (memory[i] == nullptr)
      {
        throw std::bad_alloc();
      }
    }

    shapes[0] = new (memory[0]) degtyarev::Rectangle(left_bottom, right_top);
    shapes[1] = new (memory[1]) degtyarev::Regular({0.0, 0.0}, {1.0, 0.0}, size);
    degtyarev::Polygon* const polygon = new (memory[polygon_index]) degtyarev::Polygon(points, size);
    shapes[polygon_index] = polygon;
    shapes[copy_index] = new (memory[copy_index]) degtyarev::Polygon(*polygon);
    printShapes(std::cout, shapes, count) << '\n';
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cin >> x >> y >> k;
    if (!std::cin)
    {
      throw std::invalid_argument("bad value");
    }
    degtyarev::scaleAll(shapes, count, {x, y}, k);
    printShapes(std::cout, shapes, count) << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    code = 1;
  }

  for (size_t i = 0; i < count; ++i)
  {
    if (shapes[i] != nullptr)
    {
      shapes[i]->~Shape();
    }
    free(memory[i]);
  }
  free(shapes);
  return code;
}
