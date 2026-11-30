#include "complexquad.hpp"
#include <stdexcept>
#include <algorithm>
#include <cmath>

namespace zakhvaev {
namespace {
point_t getIntersection(const point_t& a, const point_t& b, const point_t& c, const point_t& d) {
    const double denominator = (a.x - b.x) * (c.y - d.y) - (a.y - b.y) * (c.x - d.x);
    if (std::abs(denominator) < 1e-10) {
        throw std::invalid_argument("Complexquad sides do not have a unique intersection");
    }

    const double det1 = a.x * b.y - a.y * b.x;
    const double det2 = c.x * d.y - c.y * d.x;

    point_t intersection;
    intersection.x = (det1 * (c.x - d.x) - (a.x - b.x) * det2) / denominator;
    intersection.y = (det1 * (c.y - d.y) - (a.y - b.y) * det2) / denominator;

    const double epsilon = 1e-10;
    if (intersection.x < std::min(a.x, b.x) - epsilon || intersection.x > std::max(a.x, b.x) + epsilon ||
        intersection.y < std::min(a.y, b.y) - epsilon || intersection.y > std::max(a.y, b.y) + epsilon ||
        intersection.x < std::min(c.x, d.x) - epsilon || intersection.x > std::max(c.x, d.x) + epsilon ||
        intersection.y < std::min(c.y, d.y) - epsilon || intersection.y > std::max(c.y, d.y) + epsilon) {
        throw std::invalid_argument("Complexquad sides do not intersect");
    }

    return intersection;
}

double triangleArea(const point_t& a, const point_t& b, const point_t& c) {
    return std::abs((a.x - c.x) * (b.y - c.y) - (b.x - c.x) * (a.y - c.y)) / 2.0;
}

point_t getCenter(const point_t& a, const point_t& b, const point_t& c, const point_t& d) {
    return getIntersection(b, c, d, a);
}
}

Complexquad::Complexquad(const point_t& point1, const point_t& point2, const point_t& point3, const point_t& point4)
    : point1_(point1), point2_(point2), point3_(point3), point4_(point4) {}

double Complexquad::getArea() const {
    const point_t center = getCenter(point1_, point2_, point3_, point4_);
    const double area1 = triangleArea(point1_, point2_, center);
    const double area2 = triangleArea(point3_, point4_, center);
    return area1 + area2;
}

rectangle_t Complexquad::getFrameRect() const {
    const double minX = std::min({point1_.x, point2_.x, point3_.x, point4_.x});
    const double maxX = std::max({point1_.x, point2_.x, point3_.x, point4_.x});
    const double minY = std::min({point1_.y, point2_.y, point3_.y, point4_.y});
    const double maxY = std::max({point1_.y, point2_.y, point3_.y, point4_.y});
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
}

void Complexquad::move(const point_t& point) {
    const point_t center = getCenter(point1_, point2_, point3_, point4_);
    move(point.x - center.x, point.y - center.y);
}

void Complexquad::move(double dx, double dy) {
    point1_.x += dx;
    point1_.y += dy;
    point2_.x += dx;
    point2_.y += dy;
    point3_.x += dx;
    point3_.y += dy;
    point4_.x += dx;
    point4_.y += dy;
}

void Complexquad::scale(double factor) {
    if (factor <= 0.0) {
        throw std::invalid_argument("Scale factor must be positive");
    }

    const point_t center = getCenter(point1_, point2_, point3_, point4_);
    point1_.x = center.x + (point1_.x - center.x) * factor;
    point1_.y = center.y + (point1_.y - center.y) * factor;
    point2_.x = center.x + (point2_.x - center.x) * factor;
    point2_.y = center.y + (point2_.y - center.y) * factor;
    point3_.x = center.x + (point3_.x - center.x) * factor;
    point3_.y = center.y + (point3_.y - center.y) * factor;
    point4_.x = center.x + (point4_.x - center.x) * factor;
    point4_.y = center.y + (point4_.y - center.y) * factor;
}
}
