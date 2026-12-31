#include <shape-utils.hpp>

#include <stdexcept>

void alekseenko::scaleAbout(Shape & shape, const point_t & point, double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - after.x) * factor, (before.y - after.y) * factor);
}

std::ostream & alekseenko::printFrame(std::ostream & output, const rectangle_t & frame)
{
  output << "frame: width " << frame.width << ", height " << frame.height;
  output << ", center (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  return output;
}

std::ostream & alekseenko::printShape(std::ostream & output, const Shape & shape)
{
  output << "area: " << shape.getArea() << "\n";
  return printFrame(output, shape.getFrameRect());
}
