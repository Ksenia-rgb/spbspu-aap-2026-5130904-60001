#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "composite-shape.hpp"
#include "../common/complexquad.hpp"
#include "../common/rectangle.hpp"

namespace {
  zakhvaev::rectangle_t getCompositeFrame(const zakhvaev::CompositeShape& shapes)
  {
    if (shapes.empty()) {
      throw std::logic_error("Composite shape is empty");
    }

    const zakhvaev::rectangle_t first_frame = shapes.at(0).getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width / 2.0;
    double max_x = first_frame.pos.x + first_frame.width / 2.0;
    double min_y = first_frame.pos.y - first_frame.height / 2.0;
    double max_y = first_frame.pos.y + first_frame.height / 2.0;

    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const zakhvaev::rectangle_t frame = shapes.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      if (!std::isfinite(left) || !std::isfinite(right) || !std::isfinite(bottom) || !std::isfinite(top)) {
        throw std::overflow_error("Frame rectangle is out of range");
      }

      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const zakhvaev::point_t center = {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0};

    if (!std::isfinite(width) || !std::isfinite(height) || !std::isfinite(center.x) || !std::isfinite(center.y)) {
      throw std::overflow_error("Frame rectangle is out of range");
    }

    return {width, height, center};
  }

  double getTotalArea(const zakhvaev::CompositeShape& shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i) {
      total_area += shapes.at(i).getArea();
    }

    if (!std::isfinite(total_area)) {
      throw std::overflow_error("Total area is out of range");
    }

    return total_area;
  }

  void printRectangle(const zakhvaev::rectangle_t& rectangle)
  {
    std::cout << "Width: " << rectangle.width << ", height: " << rectangle.height << ", center: (" << rectangle.pos.x
              << ", " << rectangle.pos.y << ")\n";
  }

  void printComposite(const zakhvaev::CompositeShape& shapes, const char* title)
  {
    std::cout << "\n" << title << "\n";
    std::cout << "Number of figures: " << shapes.size() << "\n";

    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const zakhvaev::Shape& shape = shapes.at(i);

      std::cout << "\nFigure " << i + 1 << "\n";
      std::cout << "Area: " << shape.getArea() << "\n";
      std::cout << "Frame rectangle: ";
      printRectangle(shape.getFrameRect());
    }

    std::cout << "\nTotal area: " << getTotalArea(shapes) << "\n";

    std::cout << "Overall frame rectangle: ";
    printRectangle(getCompositeFrame(shapes));
  }

  void scaleAroundPoint(zakhvaev::CompositeShape& shapes, const zakhvaev::point_t& point, double factor)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(factor) || !(factor > 0.0)) {
      throw std::invalid_argument("Invalid scaling parameters");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i) {
      zakhvaev::Shape& shape = shapes.at(i);

      const zakhvaev::rectangle_t old_frame = shape.getFrameRect();

      shape.move(point);

      const zakhvaev::rectangle_t moved_frame = shape.getFrameRect();

      const double dx = (old_frame.pos.x - moved_frame.pos.x) * factor;

      const double dy = (old_frame.pos.y - moved_frame.pos.y) * factor;

      if (!std::isfinite(dx) || !std::isfinite(dy)) {
        throw std::overflow_error("Scaling result is out of range");
      }

      shape.scale(factor);
      shape.move(dx, dy);
    }
  }
}

int main()
{
  try {
    zakhvaev::Rectangle rectangle(4.0, 2.0, {1.0, 1.0});

    zakhvaev::Complexquad complexquad({2.0, -2.0}, {-2.0, -2.0}, {2.0, 2.0}, {-2.0, 2.0});

    zakhvaev::Rectangle nested_rectangle(3.0, 2.0, {6.0, 2.0});

    zakhvaev::Complexquad nested_complexquad({7.0, 1.0}, {3.0, 1.0}, {7.0, 5.0}, {3.0, 5.0});

    zakhvaev::PolymorphicCompositeShape nested_composite;

    nested_composite.append(static_cast< const zakhvaev::Shape& >(nested_rectangle));

    nested_composite.append(static_cast< const zakhvaev::Shape& >(nested_complexquad));

    zakhvaev::Rectangle inner_rectangle(2.0, 2.0, {-5.0, 3.0});

    zakhvaev::PolymorphicCompositeShape inner_composite;

    inner_composite.append(static_cast< const zakhvaev::Shape& >(inner_rectangle));

    inner_composite.append(static_cast< const zakhvaev::Shape& >(nested_composite));

    zakhvaev::CompositeShape figures;

    figures.append(rectangle);
    figures.append(complexquad);

    figures.append(static_cast< const zakhvaev::Shape& >(inner_composite));

    std::cout << std::fixed << std::setprecision(2);

    printComposite(figures, "Figures before scaling");

    zakhvaev::point_t scaling_point{};
    double factor = 0.0;

    std::cout << "\nEnter scaling point x, y and scaling factor: ";

    if (!(std::cin >> scaling_point.x >> scaling_point.y >> factor)) {
      std::cerr << "Error: invalid input\n";
      return 1;
    }

    if (!std::isfinite(scaling_point.x) || !std::isfinite(scaling_point.y) || !std::isfinite(factor)
        || !(factor > 0.0)) {
      std::cerr << "Error: invalid scaling parameters\n";
      return 1;
    }

    scaleAroundPoint(figures, scaling_point, factor);

    printComposite(figures, "Figures after scaling");
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  return 0;
}
