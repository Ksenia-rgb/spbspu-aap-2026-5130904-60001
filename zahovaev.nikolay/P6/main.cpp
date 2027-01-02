#include <iostream>
#include <stdexcept>
#include "comp-shape.hpp"
#include "poly-shape.hpp"
#include "../common/polygon.hpp"
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"

namespace zahovaev {
  void scaleFrom(Shape* a, double k, point_t center)
  {
    if (k <= 0) {
      throw std::logic_error("scaleFrom: k too small");
    }
    a->scale(k);
    a->move((1 - k) * center.x, (1 - k) * center.y);
  }

  rectangle_t getFrameRect(CompShape& figurs)
  {
    if (figurs.empty()) {
      throw std::logic_error("getFrameRect: size doesnt be zero");
    }
    const rectangle_t rect = figurs.get(0)->getFrameRect();
    double x_max = (rect.pos.x + rect.width / 2);
    double y_max = (rect.pos.y + rect.height / 2);
    double x_min = (rect.pos.x - rect.width / 2);
    double y_min = (rect.pos.y - rect.height / 2);
    for (size_t i = 1; i < figurs.size(); i++) {
      const rectangle_t loc_rect = figurs.get(i)->getFrameRect();
      x_max = std::max(x_max, loc_rect.pos.x + loc_rect.width / 2);
      y_max = std::max(y_max, loc_rect.pos.y + loc_rect.height / 2);
      x_min = std::min(x_min, loc_rect.pos.x - loc_rect.width / 2);
      y_min = std::min(y_min, loc_rect.pos.y - loc_rect.height / 2);
    }
    return {{(x_max + x_min) / 2, (y_max + y_min) / 2}, x_max - x_min, (y_max - y_min)};
  }

  std::ostream& checkStatus(std::ostream& out, CompShape& figurs)
  {
    double all_areas = 0;
    for (size_t j = 0; j < figurs.size(); j++) {
      const double loc_area = figurs.get(j)->getArea();
      const rectangle_t rect = figurs.get(j)->getFrameRect();
      out << "figure number: " << j << " " << loc_area << " " << rect.pos.x << " " << rect.pos.y << " " << rect.width
          << " " << rect.height << "\n";
      all_areas += loc_area;
    }
    std::cout << all_areas << "\n";
    return out;
  }

}
int main()
{
  const size_t points_size = 10;
  const double a = 23, b = 16;
  zahovaev::point_t points[points_size];
  for (size_t i = 0; i < points_size; i++) {
    points[i] = {(a * i) / 3, (b * i * i)};
  }

  zahovaev::CompShape figurs;
  zahovaev::PolyShape poly_fig;
  try {
    const zahovaev::point_t p1 = {1, 2}, p2 = {30, 4}, p3 = {5, 6};

    const size_t cnt_angles = 73;
    const double radius = 144, phi = 1.0 / 3.0;
    const zahovaev::point_t center_reg = {52, 42};

    const zahovaev::point_t center_rect = {69, 67};
    const double width = 222, height = 1489;

    zahovaev::Shape* a = zahovaev::Polygon(points, points_size).clone();

    poly_fig.append(zahovaev::Polygon(p1,p2,p3).clone());
    poly_fig.append(a);
    poly_fig.append(a);
    poly_fig.append(poly_fig.clone());

    poly_fig.merge();

    figurs.append(zahovaev::Polygon(p1, p2, p3).clone());
    figurs.append(zahovaev::Polygon(points, points_size).clone());
    figurs.append(zahovaev::Regular::fabRegRadius(cnt_angles, radius, center_reg, phi).clone());
    figurs.append(zahovaev::Rectangle(center_rect, width, height).clone());
    figurs.append(poly_fig.clone());
    zahovaev::checkStatus(std::cout, figurs) << "\n";
  } catch (...) {
    std::cerr << "S..sory i cant create figurs((((\n";
    return 1;
  }

  double k = 0;
  zahovaev::point_t users_dot = {0, 0};
  std::cin >> users_dot >> k;
  if (!std::cin || !k) {
    std::cerr << "bad input\n";
    return 1;
  }

  size_t num_of_error = 0;
  try {
    for (size_t i = 0; i < figurs.size(); i++) {
      num_of_error = i;
      zahovaev::checkStatus(std::cout, figurs) << "\n";
      zahovaev::scaleFrom(figurs.get(i), k, users_dot);
      zahovaev::checkStatus(std::cout, figurs) << "\n";
    }
    const zahovaev::rectangle_t rect = zahovaev::getFrameRect(figurs);
    std::cout << rect.pos.x << " " << rect.pos.y << " " << rect.width << " " << rect.height << "\n";
  } catch (const std::logic_error& e) {
    std::cerr << "Scale for figur " << num_of_error << " cant process\n";
    std::cerr << "With problem: " << e.what();
    return 2;
  }
}

