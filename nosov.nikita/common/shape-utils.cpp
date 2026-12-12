#include "shape-utils.hpp"
#include <stdexcept>
#include <iostream>
#include <istream>
#include <cmath>
#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

bool nosov::readScale(std::istream& input, point_t& pos, double& factor)
{
  if (!(input >> pos.x >> pos.y >> factor))
  {
    return false;
  }
  return std::isfinite(pos.x) && std::isfinite(pos.y) && std::isfinite(factor) && factor > 0;
}

void nosov::scaleShapes(Shape* const* const shapes, std::size_t count, const point_t& pos, double k)
{
  if (!std::isfinite(k) || k <= 0 || !std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Bad Input");
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t center = shapes[i]->getFrameRect().pos;
    const double dx = center.x - pos.x;
    const double dy = center.y - pos.y;
    shapes[i]->move(pos);
    shapes[i]->scale(k);
    shapes[i]->move(dx * k, dy * k);
  }
}

nosov::rectangle_t nosov::getFrameRect(const Shape* const* const shapes, std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("Empty array");
  }

  const rectangle_t frame = shapes[0]->getFrameRect();
  const double half = 2.0;

  double left = frame.pos.x - frame.width / half;
  double right = frame.pos.x + frame.width / half;
  double top = frame.pos.y + frame.height / half;
  double bottom = frame.pos.y - frame.height / half;

  for (std::size_t i = 1; i < count; ++i)
  {
    const rectangle_t current = shapes[i]->getFrameRect();

    const double cur_left = current.pos.x - current.width / half;
    const double cur_right = current.pos.x + current.width / half;
    const double cur_top = current.pos.y + current.height / half;
    const double cur_bottom = current.pos.y - current.height / half;

    if (cur_left < left)
    {
      left = cur_left;
    }

    if (cur_right > right)
    {
      right = cur_right;
    }

    if (cur_top > top)
    {
      top = cur_top;
    }

    if (cur_bottom < bottom)
    {
      bottom = cur_bottom;
    }
  }

  const double width = right - left;
  const double height = top - bottom;
  const double x = (left + right) / half;
  const double y = (top + bottom) / half;
  const point_t pos = {x, y};
  return {width, height, pos};
}

void nosov::printShapes(const Shape* const* const shapes, std::size_t count)
{
  double sum = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    std::cout << area << '\n';
    sum += area;

    const rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
  }

  std::cout << sum << '\n';

  const rectangle_t frame = getFrameRect(shapes, count);
  std::cout << frame.width << ' ' << frame.height << ' ' << frame.pos.x << ' ' << frame.pos.y << '\n';
}
