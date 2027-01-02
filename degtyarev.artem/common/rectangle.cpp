#include <rectangle.hpp>

#include <stdexcept>

#include <base-types.hpp>
#include <clone-shape.hpp>
#include <shape-utils.hpp>
#include <shape.hpp>

degtyarev::Rectangle::Rectangle(point_t left_bottom, point_t right_top):
  rect_(makeFrame(left_bottom, right_top))
{
  if ((right_top.x <= left_bottom.x) || (right_top.y <= left_bottom.y))
  {
    throw std::invalid_argument("invalid points: right_top <= left_bottom");
  }
}

double degtyarev::Rectangle::getArea() const noexcept
{
  return rect_.width * rect_.height;
}

degtyarev::rectangle_t degtyarev::Rectangle::getFrameRect() const noexcept
{
  return rect_;
}

void degtyarev::Rectangle::move(point_t pos) noexcept
{
  rect_.pos = pos;
}

void degtyarev::Rectangle::move(double dx, double dy) noexcept
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void degtyarev::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("k <= 0");
  }
  rect_.height *= k;
  rect_.width *= k;
}

degtyarev::Shape* degtyarev::Rectangle::clone() const
{
  return detail::cloneShape(*this);
}
