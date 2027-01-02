#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>

#include <base-types.hpp>
#include <polygon.hpp>
#include <rectangle.hpp>
#include <regular.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>

#include "composite-figure.hpp"
#include "composite-shape.hpp"
#include "composite-utils.hpp"

namespace
{
  std::ostream& printShapes(std::ostream& out, const degtyarev::CompositeShape& shapes)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      degtyarev::printShape(out, shapes.get(i)) << '\n';
    }
    out << degtyarev::getTotalArea(shapes) << '\n';
    return degtyarev::printFrame(out, degtyarev::getOverallFrame(shapes));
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
    shapes.append(degtyarev::Regular({0.0, 0.0}, {1.0, 0.0}, size));
    shapes.preappend(degtyarev::Rectangle(left_bottom, right_top));
    const degtyarev::Polygon polygon(points, size);
    shapes.append(polygon);
    degtyarev::CompositeFigure inner;
    inner.append(shapes.first());
    inner.append(polygon);
    degtyarev::CompositeFigure outer;
    outer.append(static_cast< const degtyarev::Shape& >(inner));
    outer.append(shapes.get(1));
    shapes.add(shapes.size() - 1, static_cast< const degtyarev::Shape& >(outer));
    printShapes(std::cout, shapes) << '\n';
    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    std::cin >> x >> y >> k;
    if (!std::cin)
    {
      throw std::invalid_argument("bad value");
    }
    degtyarev::scaleAll(shapes, {x, y}, k);
    printShapes(std::cout, shapes) << '\n';
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    code = 1;
  }
  return code;
}
