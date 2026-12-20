#include "composite-shape.hpp"
#include "rectangle.hpp"
#include <iostream>
#include <memory>

int main() {
    efremenko::CompositeShape composite;

    auto rect1 = std::make_unique<Rectangle>(point_t{0, 0}, 4.0, 3.0);
    auto rect2 = std::make_unique<Rectangle>(point_t{5, 5}, 2.0, 2.0);

    composite.add(rect1.release());
    composite.append(rect2.release());

    std::cout << "Area: " << composite.getArea() << "\n";

    composite.move(1.0, 1.0);
    composite.scale(2.0);

    return 0;
}
