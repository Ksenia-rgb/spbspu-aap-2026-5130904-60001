#include <cstddef>
#include <exception>
#include <iostream>

#include <base-types.hpp>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>
#include <triangle.hpp>

#include "composite-shape.hpp"

namespace
{
  constexpr double two = 2.0;
  constexpr double three = 3.0;
  constexpr double four = 4.0;

  void scaleAll(sumtsov::CompositeShape &shapes, const sumtsov::point_t &target, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      sumtsov::scaleAbout(shapes.get(i), target, factor);
    }
  }
}

int main()
{
  sumtsov::CompositeShape shapes;
  try
  {
    shapes.append(sumtsov::Rectangle({1.0, 1.0}, four, two));
    shapes.append(sumtsov::Triangle({0.0, 0.0}, {four, 0.0}, {0.0, three}));
    shapes.append(sumtsov::Ellipse({-two, three}, three, two));
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 2;
  }

  const auto get_shape = [&shapes](std::size_t index) -> const sumtsov::Shape &
  {
    return shapes.get(index);
  };

  std::cout << "before scaling:\n";
  sumtsov::printInfo(std::cout, shapes.size(), get_shape);

  sumtsov::point_t target = {0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> target.x >> target.y >> factor) || (factor <= 0.0))
  {
    std::cerr << "Error: invalid scale parameters\n";
    return 1;
  }

  try
  {
    scaleAll(shapes, target, factor);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  std::cout << "after scaling:\n";
  sumtsov::printInfo(std::cout, shapes.size(), get_shape);

  return 0;
}
