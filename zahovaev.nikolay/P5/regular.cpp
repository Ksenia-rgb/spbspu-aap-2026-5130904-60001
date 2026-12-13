#include "regular.hpp"

Regular::Regular(size_t cnt_angles, double area, point_t center, double phi):
  center_(center),
  cnt_angles_(cnt_angles),
  x_max_(0),
  y_max_(0),
  x_min_(0),
  y_min_(0),
  area_(area)
{
  double norm_phi = phi % (2*pi/cnt_angles);
  
}

Regular Regular::fabRegRadius(size_t cnt_angles, double radius, point_t center, double phi)D
{
  double area = 0;
  double apophema = radius*cos(pi/cnt_angles);
  area = regularArea(cnt_angles, apophema);
  return Regular(cnt_angles, area, center, phi);
}
Regular Regular::fabRegApophema(size_t cnt_angles, double apophema, point_t center, double phi)
{
  double area = 0;
  area = regularArea(cnt_angles, apophema);
  return Regular(cnt_angles, area, center, phi);
}

Regular Regular::fabRegLen(size_t cnt_angles, double len, point_t center, double phi)
{
  double area = 0;
  double apophema = a * ctg(pi/cnt_angles) / 2;
  area = regularArea(cnt_angles, apophema);
  return Regular(cnt_angles, area, center, phi);
}


double getArea() const
{
  return area_;
}
rectangle_t getFrameRect() const
{
  return {{x_min_, y_min_},{x_max_, y_max_}};
}

void move(point_t new_center)
{
  this->moveFor({new_center.x - center_.x, new_center.y - center_.y});
}
void moveFor(double x, double y)
{
  //Proverka
  center_.x += x;
  center_.y += y;
  x_max_ += x;
  x_min_ += x;
  y_max_ += y;
  y_min_ += y;
}
void scale(double k)
{
  //proverka!!
  area_ *= k*k;
}
