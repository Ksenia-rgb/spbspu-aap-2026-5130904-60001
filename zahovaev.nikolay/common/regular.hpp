#ifndef REGULAR_HPP_FILE
#define REGULAR_HPP_FILE
#include "shape.hpp"
#include <cstddef>

namespace zahovaev {
  class Regular: public Shape
  {
  public:
    Regular(const Regular& rhs);
    Regular(Regular&& rhs) noexcept;
    static Regular fabRegRadius(size_t cnt_angles, double radius, point_t center = {0, 0}, double phi = 0);
    static Regular fabRegApophema(size_t cnt_angles, double apophema, point_t center = {0, 0}, double phi = 0);
    static Regular fabRegLen(size_t cnt_angles, double len, point_t center = {0, 0}, double phi = 0);
    Regular* clone() const override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double x, double y) override;
    void scale(double k) override;
  private:
    Regular(size_t cnt_angles, double area, point_t center, double phi);
    static double regularArea(size_t cnt_angles, double apophema);
    point_t center_;
    size_t cnt_angles_;
    double x_max_, y_max_, x_min_, y_min_;
    double area_;
  };
}
#endif
