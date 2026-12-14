#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace voronova
{
  class Diamond: public Shape
  {
  public:
    Diamond(const point_t &pos, double horizontal, double vertical);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    point_t pos_;
    double horizontal_;
    double vertical_;
  };
}

#endif
