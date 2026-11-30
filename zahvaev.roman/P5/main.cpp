#include "rectangle.hpp"
#include "complexquad.hpp"

#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {
  double parseDouble(const char* text, const char* argumentName)
  {
    char* end = nullptr;
    const double value = std::strtod(text, &end);

    if (end == text || *end != '\0' || !std::isfinite(value)) {
      throw std::invalid_argument(argumentName);
    }

    return value;
  }

  void deleteShapes(zakhvaev::Shape** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  void printFrameRect(const zakhvaev::rectangle_t& rect)
  {
    std::cout << "width: " << rect.width
              << ", height: " << rect.height
              << ", center: (" << rect.pos.x
              << ", " << rect.pos.y << ")\n";
  }

  void printShapesInfo(zakhvaev::Shape* const* shapes, std::size_t count)
  {
    double totalArea = 0.0;

    for (std::size_t i = 0; i < count; ++i) {
      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "Area: " << shapes[i]->getArea() << '\n';
      std::cout << "Frame rectangle: ";
      printFrameRect(shapes[i]->getFrameRect());
      totalArea += shapes[i]->getArea();
    }

    std::cout << "Total area: " << totalArea << '\n';
  }

  zakhvaev::rectangle_t getCombinedFrameRect(
    zakhvaev::Shape* const* shapes,
    std::size_t count
  )
  {
    if (count == 0) {
      throw std::invalid_argument("No shapes");
    }

    const zakhvaev::rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < count; ++i) {
      const zakhvaev::rectangle_t frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (left < minX) {
        minX = left;
      }
      if (right > maxX) {
        maxX = right;
      }
      if (bottom < minY) {
        minY = bottom;
      }
      if (top > maxY) {
        maxY = top;
      }
    }

    return {
      maxX - minX,
      maxY - minY,
      {(minX + maxX) / 2.0, (minY + maxY) / 2.0}
    };
  }

  void scaleShapes(
    zakhvaev::Shape* const* shapes,
    std::size_t count,
    const zakhvaev::point_t& point,
    double factor
  )
  {
    for (std::size_t i = 0; i < count; ++i) {
      const zakhvaev::rectangle_t frameBefore = shapes[i]->getFrameRect();
      shapes[i]->move(zakhvaev::point_t{0.0, 0.0});
      const zakhvaev::rectangle_t frameAfter = shapes[i]->getFrameRect();

      const zakhvaev::point_t oldCenter = {
        frameBefore.pos.x - frameAfter.pos.x,
        frameBefore.pos.y - frameAfter.pos.y
      };

      const zakhvaev::point_t newCenter = {
        point.x + factor * (oldCenter.x - point.x),
        point.y + factor * (oldCenter.y - point.y)
      };

      shapes[i]->scale(factor);
      shapes[i]->move(newCenter);
    }
  }
}

int main(int argc, char* argv[])
{
  constexpr std::size_t shapeCount = 4;
  zakhvaev::Shape* shapes[shapeCount] = {};

  if (argc != 4) {
    std::cerr << "Usage: p5 <point_x> <point_y> <scale_factor>\n";
    return 1;
  }

  try {
    const zakhvaev::point_t point = {
      parseDouble(argv[1], "Invalid x coordinate"),
      parseDouble(argv[2], "Invalid y coordinate")
    };
    const double factor = parseDouble(argv[3], "Invalid scale factor");

    if (!(factor > 0.0)) {
      throw std::invalid_argument("Scale factor must be positive");
    }

    shapes[0] = new zakhvaev::Rectangle(2.0, 3.0, {-4.0, 0.0});
    shapes[1] = new zakhvaev::Rectangle(4.0, 2.0, {4.0, 0.0});
    shapes[2] = new zakhvaev::Complexquad(
      {-2.0, -1.0},
      {-2.0, 1.0},
      {2.0, -1.0},
      {2.0, 1.0}
    );
    shapes[3] = new zakhvaev::Complexquad(
      {-3.0, -2.0},
      {-3.0, 2.0},
      {3.0, -2.0},
      {3.0, 2.0}
    );

    std::cout << "Before scaling:\n";
    printShapesInfo(shapes, shapeCount);
    std::cout << "Combined frame rectangle: ";
    printFrameRect(getCombinedFrameRect(shapes, shapeCount));

    scaleShapes(shapes, shapeCount, point, factor);

    std::cout << "\nAfter scaling:\n";
    printShapesInfo(shapes, shapeCount);
    std::cout << "Combined frame rectangle: ";
    printFrameRect(getCombinedFrameRect(shapes, shapeCount));

    deleteShapes(shapes, shapeCount);
  }
  catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    deleteShapes(shapes, shapeCount);
    return 1;
  }

  return 0;
}
