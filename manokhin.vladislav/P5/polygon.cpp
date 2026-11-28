#include "geo_figures.hpp"
#include "math_oper.hpp"

Polygon::Polygon(point_t * vertices, point_t center, size_t size) :
vertices(vertices), center(center), size(size)
{}

double Polygon::getArea() const {
  double area = vertices[size-1].x * vertices[0].y - vertices[size-1].y * vertices[0].x;
  for (size_t i = 0; i < size-1; i++) {
    area += vertices[i].x * vertices[i+1].y - vertices[i].y * vertices[i+1].x;
  }
  return abs(area) * 0.5;
}

rectangle_t Polygon::getFrameRect() const {

}

void Polygon::move (const point_t p) {
  for (size_t i = 0; i < size; i++) {

  }
}

void Rectangle::move (const double x, const double y) {
  rect.pos.x += x;
  rect.pos.y += y;
}

void Rectangle::scale (const double k) {
  rect.width *= k;
  rect.height *= k;
}