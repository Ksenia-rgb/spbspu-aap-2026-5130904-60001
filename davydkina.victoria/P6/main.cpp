#include "composite-shape.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"
#include "complexquad.hpp"

#include <cstddef>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace
{
  void printFrame(rectangle_t frame)
  {
    std::cout << "Center: ("
              << frame.pos.x << ", "
              << frame.pos.y << ")\n";

    std::cout << "Width: " << frame.width << '\n';
    std::cout << "Height: " << frame.height << '\n';
  }

  void printShapes(const CompositeShape& shapes)
  {
    double totalArea = 0.0;

    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape& shape = shapes.get(i);

      rectangle_t frame = shape.getFrameRect();

      double left = frame.pos.x - frame.width / 2.0;
      double right = frame.pos.x + frame.width / 2.0;

      double bottom = frame.pos.y - frame.height / 2.0;
      double top = frame.pos.y + frame.height / 2.0;

      if (i == 0)
      {
        minX = left;
        maxX = right;
        minY = bottom;
        maxY = top;
      }
      else
      {
        if (left < minX)
        {
          minX = left;
        }

        if (right > maxX)
        {
          maxX = right;
        }

        if (bottom < minY)
        {
          minY = bottom;
        }

        if (top > maxY)
        {
          maxY = top;
        }
      }

      std::cout << "\nFigure " << i + 1 << '\n';

      std::cout << "Area: "
                << shape.getArea() << '\n';

      std::cout << "Frame rectangle:\n";

      printFrame(frame);

      totalArea += shape.getArea();
    }

    rectangle_t totalFrame;

    totalFrame.width = maxX - minX;
    totalFrame.height = maxY - minY;

    totalFrame.pos.x = (minX + maxX) / 2.0;
    totalFrame.pos.y = (minY + maxY) / 2.0;

    std::cout << "\nTotal area: " << totalArea << '\n';

    std::cout << "\nOverall frame rectangle:\n";

    printFrame(totalFrame);
  }

  void scaleAll(CompositeShape& shapes,
                point_t* centers,
                point_t referencePoint,
                double factor)
  {
    if (!std::isfinite(referencePoint.x) ||
        !std::isfinite(referencePoint.y))
    {
      throw std::invalid_argument("Invalid reference point");
    }

    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scaling factor must be positive");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape& shape = shapes.get(i);

      point_t oldCenter = centers[i];

      double dx = referencePoint.x - oldCenter.x;
      double dy = referencePoint.y - oldCenter.y;

      shape.move(dx, dy);

      shape.scale(factor);

      point_t newCenter;

      newCenter.x = referencePoint.x
        + factor * (oldCenter.x - referencePoint.x);

      newCenter.y = referencePoint.y
        + factor * (oldCenter.y - referencePoint.y);

      shape.move(newCenter.x - referencePoint.x,
                 newCenter.y - referencePoint.y);

      centers[i] = newCenter;
    }
  }
}

int main()
{
  CompositeShape shapes;

  point_t centers[4];

  try
  {
    Rectangle rectangle1(
      {1.0, 2.0},
      4.0,
      2.0
    );

    shapes.append(rectangle1);
    centers[0] = {1.0, 2.0};

    rectangle_t rectangleData = {
      3.0,
      2.0,
      {-2.0, 1.0}
    };

    Rectangle rectangle2(rectangleData);

    shapes.append(rectangle2);
    centers[1] = {-2.0, 1.0};

    Triangle triangle(
      {0.0, 0.0},
      {4.0, 0.0},
      {1.0, 3.0}
    );

    shapes.append(triangle);

    centers[2] = {
      5.0 / 3.0,
      1.0
    };

    Complexquad complexquad(
      {-2.0, -1.0},
      {2.0, 1.0},
      {-2.0, 1.0},
      {2.0, -1.0}
    );

    shapes.append(complexquad);
    centers[3] = {0.0, 0.0};

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Before scaling:\n";

    printShapes(shapes);

    point_t referencePoint;
    double factor = 0.0;

    std::cout << "\nEnter scaling point coordinates (x y): ";

    if (!(std::cin >> referencePoint.x >> referencePoint.y))
    {
      throw std::invalid_argument("Invalid scaling point input");
    }

    if (!std::isfinite(referencePoint.x) ||
        !std::isfinite(referencePoint.y))
    {
      throw std::invalid_argument("Scaling point must be finite");
    }

    std::cout << "Enter scaling factor: ";

    if (!(std::cin >> factor))
    {
      throw std::invalid_argument("Invalid scaling factor input");
    }

    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument(
        "Scaling factor must be greater than zero"
      );
    }

    scaleAll(
      shapes,
      centers,
      referencePoint,
      factor
    );

    std::cout << "\nAfter scaling:\n";

    printShapes(shapes);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';

    return 1;
  }

  return 0;
}
