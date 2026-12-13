#include "composite-shape.hpp"

#include <complexquad.hpp>
#include <rectangle.hpp>

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace
{
  zakhvaev::rectangle_t getCompositeFrame(
      const zakhvaev::CompositeShape& shapes)
  {
    if (shapes.empty())
    {
      throw std::logic_error("Composite shape is empty");
    }

    const zakhvaev::rectangle_t firstFrame =
        shapes.at(0).getFrameRect();

    double minX = firstFrame.pos.x - firstFrame.width / 2.0;
    double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
    double minY = firstFrame.pos.y - firstFrame.height / 2.0;
    double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const zakhvaev::rectangle_t frame =
          shapes.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (!std::isfinite(left) || !std::isfinite(right) ||
          !std::isfinite(bottom) || !std::isfinite(top))
      {
        throw std::overflow_error("Frame rectangle is out of range");
      }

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

    const double width = maxX - minX;
    const double height = maxY - minY;
    const zakhvaev::point_t center =
        {(minX + maxX) / 2.0, (minY + maxY) / 2.0};

    if (!std::isfinite(width) || !std::isfinite(height) ||
        !std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::overflow_error("Frame rectangle is out of range");
    }

    return {width, height, center};
  }

  double getTotalArea(const zakhvaev::CompositeShape& shapes)
  {
    double totalArea = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      totalArea += shapes.at(i).getArea();
    }

    if (!std::isfinite(totalArea))
    {
      throw std::overflow_error("Total area is out of range");
    }

    return totalArea;
  }

  void printRectangle(const zakhvaev::rectangle_t& rectangle)
  {
    std::cout << "Width: " << rectangle.width
              << ", height: " << rectangle.height
              << ", center: ("
              << rectangle.pos.x << ", "
              << rectangle.pos.y << ")\n";
  }

  void printComposite(
      const zakhvaev::CompositeShape& shapes,
      const char* title)
  {
    std::cout << "\n" << title << "\n";
    std::cout << "Number of figures: " << shapes.size() << "\n";

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const zakhvaev::Shape& shape = shapes.at(i);

      std::cout << "\nFigure " << i + 1 << "\n";
      std::cout << "Area: " << shape.getArea() << "\n";
      std::cout << "Frame rectangle: ";
      printRectangle(shape.getFrameRect());
    }

    std::cout << "\nTotal area: "
              << getTotalArea(shapes) << "\n";

    std::cout << "Overall frame rectangle: ";
    printRectangle(getCompositeFrame(shapes));
  }

  void scaleAroundPoint(
      zakhvaev::CompositeShape& shapes,
      const zakhvaev::point_t& point,
      double factor)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y) ||
        !std::isfinite(factor) || !(factor > 0.0))
    {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      zakhvaev::Shape& shape = shapes.at(i);

      const zakhvaev::rectangle_t oldFrame =
          shape.getFrameRect();

      shape.move(point);

      const zakhvaev::rectangle_t movedFrame =
          shape.getFrameRect();

      const double dx =
          (oldFrame.pos.x - movedFrame.pos.x) * factor;

      const double dy =
          (oldFrame.pos.y - movedFrame.pos.y) * factor;

      if (!std::isfinite(dx) || !std::isfinite(dy))
      {
        throw std::overflow_error("Scaling result is out of range");
      }

      shape.scale(factor);
      shape.move(dx, dy);
    }
  }
}

int main()
{
  try
  {
    zakhvaev::Rectangle rectangle(
        4.0, 2.0, {1.0, 1.0});

    zakhvaev::Complexquad complexquad(
        {2.0, -2.0},
        {-2.0, -2.0},
        {2.0, 2.0},
        {-2.0, 2.0}
    );

    zakhvaev::Rectangle nestedRectangle(
        3.0, 2.0, {6.0, 2.0});

    zakhvaev::Complexquad nestedComplexquad(
        {7.0, 1.0},
        {3.0, 1.0},
        {7.0, 5.0},
        {3.0, 5.0}
    );

    zakhvaev::PolymorphicCompositeShape nestedComposite;

    nestedComposite.append(
        static_cast<const zakhvaev::Shape&>(nestedRectangle));

    nestedComposite.append(
        static_cast<const zakhvaev::Shape&>(nestedComplexquad));

    zakhvaev::Rectangle innerRectangle(
        2.0, 2.0, {-5.0, 3.0});

    zakhvaev::PolymorphicCompositeShape innerComposite;

    innerComposite.append(
        static_cast<const zakhvaev::Shape&>(innerRectangle));

    innerComposite.append(
        static_cast<const zakhvaev::Shape&>(nestedComposite));

    zakhvaev::CompositeShape figures;

    figures.append(rectangle);
    figures.append(complexquad);

    figures.append(
        static_cast<const zakhvaev::Shape&>(innerComposite));

    std::cout << std::fixed << std::setprecision(2);

    printComposite(figures, "Figures before scaling");

    zakhvaev::point_t scalingPoint{};
    double factor = 0.0;

    std::cout << "\nEnter scaling point x, y and scaling factor: ";

    if (!(std::cin >> scalingPoint.x >> scalingPoint.y >> factor))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }

    if (!std::isfinite(scalingPoint.x) ||
        !std::isfinite(scalingPoint.y) ||
        !std::isfinite(factor) || !(factor > 0.0))
    {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    scaleAroundPoint(figures, scalingPoint, factor);

    printComposite(figures, "Figures after scaling");
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  return 0;
}
