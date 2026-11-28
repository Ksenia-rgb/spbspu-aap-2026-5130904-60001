#include <iostream>
#include <stdexcept>
#include <utility>

#include "composite-shape.hpp"
#include "rectangle.hpp"
#include "regular.hpp"

namespace degtyarev
{
  void printAreas(const CompositeShape& shapes)
  {
    std::cout << "size " << shapes.size() << ":";
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      std::cout << ' ' << shapes.get(i).getArea();
    }
    std::cout << '\n';
  }
}

int main()
{
  degtyarev::CompositeShape a;
  degtyarev::printAreas(a);

  a.append(degtyarev::Rectangle({0.0, 0.0}, {2.0, 2.0}));
  a.append(degtyarev::Regular({0.0, 0.0}, 1.0, 4));
  a.preappend(degtyarev::Rectangle({0.0, 0.0}, {1.0, 1.0}));
  a.add(1, degtyarev::Rectangle({0.0, 0.0}, {3.0, 1.0}));
  degtyarev::printAreas(a);
  std::cout << "first " << a.first().getArea() << ", last " << a.last().getArea() << '\n';

  degtyarev::CompositeShape b(a);
  a.remove(1);
  degtyarev::printAreas(a);
  degtyarev::printAreas(b);

  a.dropFirst();
  a.dropLast();
  degtyarev::printAreas(a);

  a = b;
  degtyarev::printAreas(a);

  degtyarev::CompositeShape c(std::move(b));
  degtyarev::printAreas(b);
  degtyarev::printAreas(c);

  b = std::move(c);
  degtyarev::printAreas(b);
  degtyarev::printAreas(c);

  try
  {
    a.at(10);
  }
  catch (const std::out_of_range& e)
  {
    std::cout << "at: " << e.what() << '\n';
  }

  a.clear();
  std::cout << "empty " << a.empty() << '\n';
  try
  {
    a.dropLast();
  }
  catch (const std::out_of_range& e)
  {
    std::cout << "dropLast: " << e.what() << '\n';
  }

  a.append(degtyarev::Rectangle({0.0, 0.0}, {2.0, 2.0}));
  degtyarev::printAreas(a);
  return 0;
}