#include <cstddef>
#include <exception>
#include <iostream>

#include <base-types.hpp>
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <shape.hpp>
#include <shape-utils.hpp>
#include <triangle.hpp>

namespace
{
  constexpr double two = 2.0;
  constexpr double three = 3.0;
  constexpr double four = 4.0;

  void scaleAll(sumtsov::Shape *const *const shapes, std::size_t count, const sumtsov::point_t &target, double factor)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      sumtsov::scaleAbout(*shapes[i], target, factor);
    }
  }

  void destroyAll(sumtsov::Shape *const *const shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  constexpr std::size_t count = 3;
  sumtsov::Shape *shapes[count] = {nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new sumtsov::Rectangle({1.0, 1.0}, four, two);
    shapes[1] = new sumtsov::Triangle({0.0, 0.0}, {four, 0.0}, {0.0, three});
    shapes[2] = new sumtsov::Ellipse({-two, three}, three, two);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    destroyAll(shapes, count);
    return 2;
  }

  const auto get_shape = [&shapes](std::size_t index) -> const sumtsov::Shape &
  {
    return *shapes[index];
  };

  std::cout << "before scaling:\n";
  sumtsov::printInfo(std::cout, count, get_shape);

  sumtsov::point_t target = {0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> target.x >> target.y >> factor) || (factor <= 0.0))
  {
    std::cerr << "Error: invalid scale parameters\n";
    destroyAll(shapes, count);
    return 1;
  }

  try
  {
    scaleAll(shapes, count, target, factor);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    destroyAll(shapes, count);
    return 1;
  }

  std::cout << "after scaling:\n";
  sumtsov::printInfo(std::cout, count, get_shape);

  destroyAll(shapes, count);
  return 0;
}
