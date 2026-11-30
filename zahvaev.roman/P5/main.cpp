#include "rectangle.hpp"
#include "complexquad.hpp"
#include <iostream>

int main() {
    using namespace zakhvaev;
    const std::size_t shapeCount = 4;
    Shape* shapes[shapeCount] = {
        new Rectangle(2.0, 3.0, {-4.0, 0.0}),
        new Rectangle(4.0, 2.0, {4.0, 0.0}),
        new Complexquad(
            {-2.0, -1.0}, {-2.0, 1.0},
            {2.0, -1.0}, {2.0, 1.0}),
        new Complexquad(
            {-3.0, -2.0}, {-3.0, 2.0},
            {3.0, -2.0}, {3.0, 2.0})
    };
    std::cout << "Created " << shapeCount << " shapes." << std::endl;

    for (std::size_t i = 0; i < shapeCount; ++i) {
        delete shapes[i];
    }
    return 0;
}
