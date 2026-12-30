#include "diamond.hpp"

voronova::Diamond::Diamond(const point_t &pos, double horizontal, double vertical):
  pos_(pos),
  horizontal_(horizontal),
  vertical_(vertical)
{}
double voronova::Diamond::getArea() const
{
  return (vertical_ * horizontal_) / 2;
};

voronova::rectangle_t voronova::Diamond::getFrameRect() const
{
  rectangle_t rect = {horizontal_, vertical_, pos_};
  return rect;
};

void voronova::Diamond::move(const point_t &point)
{
  pos_.x += point.x;
  pos_.y += point.y;
};

void voronova::Diamond::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
};

void voronova::Diamond::scale(double k)
{
  horizontal_ *= k;
  vertical_ *= k;
};

voronova::Shape* voronova::Diamond::clone() const
{
  return new voronova::Diamond(*this);
}
