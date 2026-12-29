#include "rectangle.hpp"
#include "polygon.hpp"
#include "regular.hpp"
#include "base-types.hpp"
#include <iostream>

void scaleFrom(Shape* a, double k, point_t center)
{
  if (k <= 0) {
    throw std::logic_error("scaleFrom: k too small");
  }
  a->scale(k);
  a->move((1 - k) * center.x, (1 - k) * center.y);
}

rectangle_t getFrameRect(Shape** shapes, size_t size)
{
  if (!size) {
    throw std::logic_error("getFrameRect: size doesnt be zero");
  }
  rectangle_t rect = shapes[0]->getFrameRect();
  double x_max = (rect.pos.x + rect.width / 2);
  double y_max = (rect.pos.y + rect.height / 2);
  double x_min = (rect.pos.x - rect.width / 2);
  double y_min = (rect.pos.y - rect.height / 2);
  for (size_t i = 1; i < size; i++) {
    rectangle_t loc_rect = shapes[i]->getFrameRect();
    x_max = std::max(x_max, loc_rect.pos.x + loc_rect.width / 2);
    y_max = std::max(y_max, loc_rect.pos.y + loc_rect.height / 2);
    x_min = std::min(x_min, loc_rect.pos.x - loc_rect.width / 2);
    y_min = std::min(y_min, loc_rect.pos.y - loc_rect.height / 2);
  }
  return {{(x_max + x_min) / 2, (y_max + y_min) / 2}, x_max - x_min, (y_max - y_min)};
}

std::ostream& check_status(std::ostream& out, Shape** figurs, size_t size = 4)
{
  double all_areas = 0;
  for (size_t j = 0; j < size; j++) {
    double loc_area = figurs[j]->getArea();
    rectangle_t rect = figurs[j]->getFrameRect();
    out << "figure number: " << j << " " << loc_area << " " << rect.pos.x << " " << rect.pos.y << " " << rect.width
        << " " << rect.height << "\n";
    all_areas += loc_area;
  }
  std::cout << all_areas << "\n\n";
  return out;
}

void clear(Shape** figurs, size_t size)
{
  for (size_t i = 0; i < size; i++) {
    delete figurs[i];
  }
}

int main()
{
  point_t points[10];
  for (size_t i = 0; i < 10; i++) {
    points[i] = {(23.0 * i) / 3, (16.0 * i * i)};
  }

  size_t size_f = 0;
  Shape* figurs[4];
  try
  {
    figurs[size_f++] = new Polygon({1, 2}, {30, 4}, {5, 6});
    figurs[size_f++] = new Polygon(points, 10);
    figurs[size_f++] = new Regular(Regular::fabRegRadius(73, 144, {52, 42}, 1.0 / 3.0));
    figurs[size_f++] = new Rectangle({21, 67}, 222, 1489);
  } catch(...) {
    std::cerr << "S..sory i cant create figurs((((\n";
    clear(figurs, size_f);
  }

  double k = 0;
  point_t users_dot = {0, 0};
  std::cin >> k >> users_dot;
  if (!std::cin || !k) {
    check_status(std::cout, figurs);
    clear(figurs, size_f);
    std::cerr << "bad input\n";
    return 1;
  }

  size_t num_of_error = 0;
  try
  {
    for (size_t i = 0; i < 4; i++) {
      num_of_error = i;
      check_status(std::cout, figurs);
      scaleFrom(figurs[i], k, users_dot);
      check_status(std::cout, figurs);
    }
  } catch(...) {
    clear(figurs, size_f);
    std::cerr << "Scale for figur " << num_of_error << " cant process\n";
    return 2;
  }
  clear(figurs, size_f);
}

