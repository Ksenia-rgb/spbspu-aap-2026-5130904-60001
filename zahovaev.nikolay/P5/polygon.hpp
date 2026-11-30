#ifndef POLYGON_HPP_FILE
#define POLYGON_HPP_FILE
#include <shape.hpp>
class Polygon : public Shape
{
public:
  Polygon();
  Polygon(point_t p1, point_t p2, point_t p3);
  Polygon(point_t* pounts);
  Polygon(point_t* points, size_t size);
  ~Polygon();

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t new_center) override;
  void moveFor(double x, double y) override;
  void scale(double k) override;
private:
  point_t center_;
  const point_t* vertexes_;
  size_t size_;
  double x_max_, y_max_, x_min_, y_min_;
}


#endif
