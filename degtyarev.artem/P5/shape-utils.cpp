#include "shape-utils.hpp"

#include <algorithm>
#include <stdexcept>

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

  rectangle_t getOverallFrame(const Shape* const* arr, size_t size)
  {
    if (size == 0)
    {
      throw std::invalid_argument("empty array");
    }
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
