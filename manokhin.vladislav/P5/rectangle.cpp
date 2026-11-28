#include "geo_figures.hpp"

Rectangle::Rectangle(const double width, const double height, const point_t pos):
rect(rectangle_t(width, height, pos))
{}

double Rectangle::getArea() const {
  return rect.width * rect.height;
}

rectangle_t Rectangle::getFrameRect() const {
  return rectangle_t(rect.width, rect.height, rect.pos);
}

void Rectangle::move (const point_t p) {
  rect.pos = p;
}

void Rectangle::move (const double x, const double y) {
  rect.pos.x += x;
  rect.pos.y += y;
}

void Rectangle::scale (const double k) {
  rect.width *= k;
  rect.height *= k;
}
