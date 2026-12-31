#ifndef RECTANGLE_HPP_FILE
#define RECTANGLE_HPP_FILE
#include "shape.hpp"

namespace zahovaev {
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t center, double width, double height);
    Rectangle(const Rectangle& rhs);
    ~Rectangle() = default;
    Rectangle* clone() const override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_center) override;
    void move(double x, double y) override;
    void scale(double k) override;
  private:
    rectangle_t rectangle_;
  };
}
#endif
