#include "square.hpp"

erin::Square::Square(const point_t &pos, double side):
  Rectangle(pos, side, side)
{}

erin::Shape *erin::Square::clone() const
{
  return new Square(*this);
}
