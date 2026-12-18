#include <shape-utils.hpp>

#include <cstddef>
#include <functional>
#include <ostream>

#include <base-types.hpp>
#include <shape.hpp>

void sumtsov::scaleAbout(Shape &shape, const point_t &target, double factor)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(target);
  const point_t moved = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move(factor * (before.x - moved.x), factor * (before.y - moved.y));
}

void sumtsov::printFrame(std::ostream &out, const rectangle_t &frame)
{
  out << "center (" << frame.pos.x << ", " << frame.pos.y << ") ";
  out << "width " << frame.width << " height " << frame.height << '\n';
}

void sumtsov::printInfo(
    std::ostream &out, std::size_t count, const std::function< const Shape &(std::size_t) > &get_shape)
{
  constexpr double two = 2.0;
  if (count == 0)
  {
    out << "total area 0\n";
    return;
  }

  double total = 0.0;
  const rectangle_t first = get_shape(0).getFrameRect();
  double left = first.pos.x - first.width / two;
  double right = first.pos.x + first.width / two;
  double bottom = first.pos.y - first.height / two;
  double top = first.pos.y + first.height / two;

  for (std::size_t i = 0; i < count; ++i)
  {
    const Shape &shape = get_shape(i);
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();

    out << "shape " << i << " area " << area << '\n';
    out << "shape " << i << " frame ";
    printFrame(out, frame);
    total += area;

    const double f_left = frame.pos.x - frame.width / two;
    const double f_right = frame.pos.x + frame.width / two;
    const double f_bottom = frame.pos.y - frame.height / two;
    const double f_top = frame.pos.y + frame.height / two;

    left = (f_left < left) ? f_left : left;
    right = (f_right > right) ? f_right : right;
    bottom = (f_bottom < bottom) ? f_bottom : bottom;
    top = (f_top > top) ? f_top : top;
  }

  out << "total area " << total << '\n';
  out << "total frame ";
  printFrame(out, {right - left, top - bottom, {(left + right) / two, (bottom + top) / two}});
}
