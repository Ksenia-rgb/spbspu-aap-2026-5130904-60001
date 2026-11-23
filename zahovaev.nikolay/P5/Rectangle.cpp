#include "Rectangle.hpp"

Rectangle::Rectangle():
  rectangle_()
{
  rectangle_ = {{0, 0}, 1, 1};
}

Rectangle::Rectangle(point_t center, double width, double height):
  rectange_()
{
  if (height == 0 || width == 0) {
    throw std::logic_error("Rectangle::Rectangle(point_t, double, double): Area cant be zero");
  }
  rectangle_ = {center, width, height};
}

double Rectangle::getArea() const
{
  if (rectangle_.width > DOUBLEMAX / rectangle_.height) {
    throw std::logic_error("Rectangle::getArea(): Overflow");
  }
  return rectangle_.width * rectangle_.height;
}

rectangle_t getFrameRect() const
{
  return rectangle_;
}

void Rectangle::move(point_t new_center)
{
  rectangle_.pos = new_center;
}

void Rectangle::move(double x, double y)
{
  if (rectangle_.pos.x > DOUBLEMAX - x || rectangle_.pos.y > DOUBLEMAX - y) {
    throw std::logic_error("Rectangle::move(double, double): Overflow");
  }
  rectangle_.pos = {rectangle_.pos.x + x, rectangle_.pos.y + y};
}

void Rectangle::scale(double k)
{
  if (rectangle_.pos.x > DOUBLEMAX / k || rectangle_.pos.y > DOUBLEMAX / k) {
    throw std::logic_error("Rectangle::scale(double): Overflow");
  }
  rectangle_.pos = {rectangle_.pos.x*k, rectangle_.pos.y*k};
}
