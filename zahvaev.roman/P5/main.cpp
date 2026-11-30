#include "rectangle.hpp"
#include "complexquad.hpp"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace {
using namespace zakhvaev;

void deleteShapes(Shape** shapes, std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        delete shapes[i];
        shapes[i] = nullptr;
    }
}

void printFrameRect(const rectangle_t& rect) {
    std::cout << "width: " << rect.width
              << ", height: " << rect.height
              << ", center: (" << rect.pos.x
              << ", " << rect.pos.y << ")\n";
}

void printShapesInfo(Shape** shapes, std::size_t count) {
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

rectangle_t getCombinedFrameRect(Shape** shapes, std::size_t count) {
    if (count == 0) {
        throw std::invalid_argument("No shapes");
    }

    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < count; ++i) {
        rectangle_t frame = shapes[i]->getFrameRect();
        const double left = frame.pos.x - frame.width / 2.0;
        const double right = frame.pos.x + frame.width / 2.0;
        const double bottom = frame.pos.y - frame.height / 2.0;
        const double top = frame.pos.y + frame.height / 2.0;

        if (left < minX) minX = left;
        if (right > maxX) maxX = right;
        if (bottom < minY) minY = bottom;
        if (top > maxY) maxY = top;
    }

    return {
        maxX - minX,
        maxY - minY,
        {(minX + maxX) / 2.0, (minY + maxY) / 2.0}
    };
}

void scaleShapes(Shape** shapes, std::size_t count, const point_t& point, double factor) {
    for (std::size_t i = 0; i < count; ++i) {
        const rectangle_t frameBefore = shapes[i]->getFrameRect();
        shapes[i]->move(point_t{0.0, 0.0});
        const rectangle_t frameAfter = shapes[i]->getFrameRect();

        const point_t oldCenter = {
            frameBefore.pos.x - frameAfter.pos.x,
            frameBefore.pos.y - frameAfter.pos.y
        };

        const point_t newCenter = {
            point.x + factor * (oldCenter.x - point.x),
            point.y + factor * (oldCenter.y - point.y)
        };

        shapes[i]->scale(factor);
        shapes[i]->move(newCenter);
    }
}
}

int main() {
    using namespace zakhvaev;
    const std::size_t shapeCount = 4;
    Shape* shapes[shapeCount] = {};

    try {
        shapes[0] = new Rectangle(2.0, 3.0, {-4.0, 0.0});
        shapes[1] = new Rectangle(4.0, 2.0, {4.0, 0.0});
        shapes[2] = new Complexquad(
            {-2.0, -1.0}, {-2.0, 1.0},
            {2.0, -1.0}, {2.0, 1.0}
        );
        shapes[3] = new Complexquad(
            {-3.0, -2.0}, {-3.0, 2.0},
            {3.0, -2.0}, {3.0, 2.0}
        );

        point_t point;
        double factor;

        std::cout << "Enter scaling point (x y): ";
        if (!(std::cin >> point.x >> point.y)
            || !std::isfinite(point.x)
            || !std::isfinite(point.y)) {
            throw std::invalid_argument("Invalid point coordinates");
        }

        std::cout << "Enter scaling factor: ";
        if (!(std::cin >> factor) || !std::isfinite(factor) || factor <= 0.0) {
            throw std::invalid_argument("Scaling factor must be positive");
        }

        std::cout << "\nBefore scaling:\n";
        printShapesInfo(shapes, shapeCount);
        std::cout << "Combined frame rectangle: ";
        printFrameRect(getCombinedFrameRect(shapes, shapeCount));

        scaleShapes(shapes, shapeCount, point, factor);

        std::cout << "\nAfter scaling:\n";
        printShapesInfo(shapes, shapeCount);
        std::cout << "Combined frame rectangle: ";
        printFrameRect(getCombinedFrameRect(shapes, shapeCount));

        deleteShapes(shapes, shapeCount);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        deleteShapes(shapes, shapeCount);
        return 1;
    }

    return 0;
}
