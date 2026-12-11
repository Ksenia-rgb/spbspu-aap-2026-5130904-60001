#include <iostream>
#include <stdexcept>

#include "composite-shape.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape-utils.hpp"

namespace degtyarev
{
  double getTotalArea(const CompositeShape& shapes)
  {
    double sum = 0.0;
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      sum += shapes.get(i).getArea();
    }
    return sum;
  }

  rectangle_t getOverallFrame(const CompositeShape& shapes)
  {
    rectangle_t rec = shapes.first().getFrameRect();
    for (size_t i = 1; i < shapes.size(); ++i)
    {
      rec = unite(rec, shapes.get(i).getFrameRect());
    }
    return rec;
  }

  void printShapes(const CompositeShape& shapes)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      std::cout << shapes.get(i).getArea() << ' ';
      printFrame(shapes.get(i).getFrameRect());
      std::cout << '\n';
    }

    std::cout << getTotalArea(shapes) << '\n';
    printFrame(getOverallFrame(shapes));
    std::cout << '\n';
  }

  void scaleAll(CompositeShape& shapes, point_t point, double k)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      scaleFromPoint(shapes.get(i), point, k);
    }
  }
}

int main()
{
  int code = 0;
  const size_t size = 3;
  const degtyarev::point_t points[size] = {{0.0, 0.0}, {6.0, 0.0}, {0.0, 3.0}};
  const degtyarev::point_t left_bottom = {1.0, 2.0};
  const degtyarev::point_t right_top = {5.0, 7.0};
  try
  {
    degtyarev::CompositeShape shapes;
    shapes.append(degtyarev::Regular({0.0, 0.0}, {1.0, 0.0}, 3));
    shapes.preappend(degtyarev::Rectangle(left_bottom, right_top));
    const degtyarev::Polygon polygon(points, size);
    shapes.append(polygon);
    shapes.add(2, polygon);
    degtyarev::printShapes(shapes);
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cin >> x >> y >> k;
    if (!std::cin)
    {
      throw std::invalid_argument("bad value");
    }
    degtyarev::scaleAll(shapes, {x, y}, k);
    degtyarev::printShapes(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    code = 1;
  }
  return code;
}
