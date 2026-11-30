#include "complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double epsilon = 1e-10;

  zakhvaev::point_t getIntersection(
    const zakhvaev::point_t& point1,
    const zakhvaev::point_t& point2,
    const zakhvaev::point_t& point3,
    const zakhvaev::point_t& point4
  )
  {
    const double denominator =
      (point1.x - point2.x) * (point3.y - point4.y)
      - (point1.y - point2.y) * (point3.x - point4.x);

    if (std::abs(denominator) < epsilon) {
      throw std::invalid_argument("Complexquad has no unique intersection");
    }

    const double determinant1 = point1.x * point2.y - point1.y * point2.x;
    const double determinant2 = point3.x * point4.y - point3.y * point4.x;

    const zakhvaev::point_t intersection = {
      (determinant1 * (point3.x - point4.x) - (point1.x - point2.x) * determinant2)
        / denominator,
      (determinant1 * (point3.y - point4.y) - (point1.y - point2.y) * determinant2)
        / denominator
    };

    if (
      intersection.x < std::min(point1.x, point2.x) - epsilon
      || intersection.x > std::max(point1.x, point2.x) + epsilon
      || intersection.y < std::min(point1.y, point2.y) - epsilon
      || intersection.y > std::max(point1.y, point2.y) + epsilon
      || intersection.x < std::min(point3.x, point4.x) - epsilon
      || intersection.x > std::max(point3.x, point4.x) + epsilon
      || intersection.y < std::min(point3.y, point4.y) - epsilon
      || intersection.y > std::max(point3.y, point4.y) + epsilon
    ) {
      throw std::invalid_argument("Complexquad sides do not intersect");
    }

    return intersection;
  }

  zakhvaev::point_t getCenter(
    const zakhvaev::point_t& point1,
    const zakhvaev::point_t& point2,
    const zakhvaev::point_t& point3,
    const zakhvaev::point_t& point4
  )
  {
    return getIntersection(point2, point3, point4, point1);
  }

  double getTriangleArea(
    const zakhvaev::point_t& point1,
    const zakhvaev::point_t& point2,
    const zakhvaev::point_t& point3
  )
  {
    return std::abs(
      (point1.x - point3.x) * (point2.y - point3.y)
      - (point2.x - point3.x) * (point1.y - point3.y)
    ) / 2.0;
  }

  zakhvaev::point_t scalePoint(
    const zakhvaev::point_t& point,
    const zakhvaev::point_t& center,
    double factor
  )
  {
    const zakhvaev::point_t scaledPoint = {
      center.x + (point.x - center.x) * factor,
      center.y + (point.y - center.y) * factor
    };

    if (!std::isfinite(scaledPoint.x) || !std::isfinite(scaledPoint.y)) {
      throw std::overflow_error("Scaled Complexquad coordinates are out of range");
    }

    return scaledPoint;
  }
}

zakhvaev::Complexquad::Complexquad(
  const zakhvaev::point_t& point1,
  const zakhvaev::point_t& point2,
  const zakhvaev::point_t& point3,
  const zakhvaev::point_t& point4
):
  point1_(point1),
  point2_(point2),
  point3_(point3),
  point4_(point4)
{
  if (
    !std::isfinite(point1.x) || !std::isfinite(point1.y)
    || !std::isfinite(point2.x) || !std::isfinite(point2.y)
    || !std::isfinite(point3.x) || !std::isfinite(point3.y)
    || !std::isfinite(point4.x) || !std::isfinite(point4.y)
  ) {
    throw std::invalid_argument("Complexquad coordinates must be finite");
  }

  getCenter(point1_, point2_, point3_, point4_);
}

double zakhvaev::Complexquad::getArea() const
{
  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  const double firstArea = getTriangleArea(point1_, point2_, center);
  const double secondArea = getTriangleArea(point3_, point4_, center);

  return firstArea + secondArea;
}

zakhvaev::rectangle_t zakhvaev::Complexquad::getFrameRect() const
{
  const double minX = std::min({point1_.x, point2_.x, point3_.x, point4_.x});
  const double maxX = std::max({point1_.x, point2_.x, point3_.x, point4_.x});
  const double minY = std::min({point1_.y, point2_.y, point3_.y, point4_.y});
  const double maxY = std::max({point1_.y, point2_.y, point3_.y, point4_.y});

  return {
    maxX - minX,
    maxY - minY,
    {(minX + maxX) / 2.0, (minY + maxY) / 2.0}
  };
}

void zakhvaev::Complexquad::move(const zakhvaev::point_t& point)
{
  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  move(point.x - center.x, point.y - center.y);
}

void zakhvaev::Complexquad::move(double dx, double dy)
{
  point1_.x += dx;
  point1_.y += dy;
  point2_.x += dx;
  point2_.y += dy;
  point3_.x += dx;
  point3_.y += dy;
  point4_.x += dx;
  point4_.y += dy;
}

void zakhvaev::Complexquad::scale(double factor)
{
  if (!std::isfinite(factor) || !(factor > 0.0)) {
    throw std::invalid_argument("Scale factor must be positive and finite");
  }

  const zakhvaev::point_t center = getCenter(point1_, point2_, point3_, point4_);
  const zakhvaev::point_t scaledPoint1 = scalePoint(point1_, center, factor);
  const zakhvaev::point_t scaledPoint2 = scalePoint(point2_, center, factor);
  const zakhvaev::point_t scaledPoint3 = scalePoint(point3_, center, factor);
  const zakhvaev::point_t scaledPoint4 = scalePoint(point4_, center, factor);

  point1_ = scaledPoint1;
  point2_ = scaledPoint2;
  point3_ = scaledPoint3;
  point4_ = scaledPoint4;
}
