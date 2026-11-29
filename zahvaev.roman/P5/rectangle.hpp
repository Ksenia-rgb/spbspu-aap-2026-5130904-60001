#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"

namespace zakhvaev {
class Rectangle : public Shape {
  rectangle_t rect_; 
public:
  Rectangle(double width, double height, point_t pos) {}
};
}

#endif