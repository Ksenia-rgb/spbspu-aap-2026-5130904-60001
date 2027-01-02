#include "polygon.hpp"
#include "base-types.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>

namespace zahovaev {
  void Polygon::checkOverflowInAreaCounter(size_t i2, size_t i1) const
  {
    if (!i1) {
      i1 = i2 - 1;
    }
    isNotOverflow(vertexes_[i1].x / 2, vertexes_[i2].y, umn);
    isNotOverflow(vertexes_[i1].y / 2, vertexes_[i2].x, umn);
    isNotOverflow(vertexes_[i1].x / 2 * vertexes_[i2].y, -(vertexes_[i1].y / 2 * vertexes_[i2].x), slozh);
  }
  Polygon::Polygon(point_t p1, point_t p2, point_t p3):
    center_({0, 0}),
    vertexes_(new point_t[3]),
    size_(3),
    x_max_(0),
    y_max_(0),
    x_min_(0),
    y_min_(0),
    area_(0)
  {
    center_ = point_t{(p1.x / 3 + p2.x / 3 + p3.x / 3), (p1.y / 3 + p2.y / 3 + p3.y / 3)};
    vertexes_[0] = p1;
    vertexes_[1] = p2;
    vertexes_[2] = p3;
    x_max_ = std::max(p1.x, std::max(p2.x, p3.x));
    y_max_ = std::max(p1.y, std::max(p2.y, p3.y));
    x_min_ = std::min(p1.x, std::min(p2.x, p3.x));
    y_min_ = std::min(p1.y, std::min(p2.y, p3.y));
    try {
      isNotOverflow(x_max_ - x_min_, y_max_ - y_min_, umn);
    } catch (...) {
      throw std::logic_error("Polygon::Polygon(point_t, point_t, point_t): area id Overflow");
    }
    area_ = (x_max_ - x_min_) * (y_max_ - y_min_) / 2;
  }

  Polygon::Polygon(point_t* points, size_t size):
    center_({0, 0}),
    vertexes_(new point_t[size]),
    size_(size),
    x_max_(points[0].x),
    y_max_(points[0].y),
    x_min_(points[0].x),
    y_min_(points[0].y),
    area_(0)
  {
    for (size_t i = 0; i < size; i++) {
      vertexes_[i] = points[i];
      x_max_ = std::max(x_max_, points[i].x);
      x_min_ = std::min(x_min_, points[i].x);
      y_max_ = std::max(y_max_, points[i].y);
      y_min_ = std::min(y_min_, points[i].y);
    }
    try {
      area_ = this->polygonArea();
      center_ = this->polygonCenter();
    } catch (...) {
      throw std::logic_error("Polygon::Polygon(point_t *, size_t): Overflow");
    }
  }

  Polygon::Polygon(const Polygon& rhs):
    center_(rhs.center_),
    vertexes_(new point_t[rhs.size_]),
    size_(rhs.size_),
    x_max_(rhs.x_max_),
    y_max_(rhs.y_max_),
    x_min_(rhs.x_min_),
    y_min_(rhs.y_min_),
    area_(rhs.area_)
  {
    for (size_t i = 0; i < size_; i++) {
      vertexes_[i] = rhs.vertexes_[i];
    }
  }

  Polygon* Polygon::clone() const
  {
    return new Polygon(*this);
  }

  Polygon::~Polygon()
  {
    delete[] vertexes_;
  }

  double Polygon::polygonArea() const
  {
    try {
      this->checkOverflowInAreaCounter(0, size_ - 1);
      double area = vertexes_[size_ - 1].x / 2 * vertexes_[0].y - vertexes_[size_ - 1].y / 2 * vertexes_[0].x;
      for (size_t i = 0; i < size_ - 1; i++) {
        this->checkOverflowInAreaCounter(i + 1);
        area += vertexes_[i].x / 2 * vertexes_[i + 1].y - vertexes_[i].y / 2 * vertexes_[i + 1].x;
      }
      return area;
    } catch (...) {
      throw std::logic_error("Polygon::polygonArea(): Overflow");
    }
  }

  double Polygon::getArea() const
  {
    return area_;
  }

  point_t Polygon::polygonCenter() const
  {
    const double six = 6;
    double cx = 0;
    double cy = 0;
    try {
      for (size_t i = 0; i < size_ - 1; i++) {
        isNotOverflow(vertexes_[i].x, vertexes_[i + 1].x, slozh);
        this->checkOverflowInAreaCounter(i + 1);
        isNotOverflow(vertexes_[i].x + vertexes_[i + 1].x,
            vertexes_[i].x * vertexes_[i + 1].y - vertexes_[i].y * vertexes_[i + 1].x, umn);
        cx += (vertexes_[i].x + vertexes_[i + 1].x)
            * (vertexes_[i].x * vertexes_[i + 1].y - vertexes_[i + 1].x * vertexes_[i].y);
        isNotOverflow(vertexes_[i].y, vertexes_[i + 1].y, slozh);
        this->checkOverflowInAreaCounter(i + 1);
        isNotOverflow(vertexes_[i].x + vertexes_[i + 1].x,
            vertexes_[i].x * vertexes_[i + 1].y - vertexes_[i].y * vertexes_[i + 1].x, umn);
        cy += (vertexes_[i].y + vertexes_[i + 1].y)
            * (vertexes_[i].y * vertexes_[i + 1].x - vertexes_[i + 1].y * vertexes_[i].x);
      }
    } catch (...) {
      throw std::logic_error("Polygon::polygonCenter: Overflow");
    }
    return {cx / six / area_, cy / six / area_};
  }

  rectangle_t Polygon::getFrameRect() const
  {
    return {{(x_max_ / 2 + x_min_ / 2), (y_max_ / 2 + y_min_ / 2)}, x_max_ - x_min_, (y_max_ - y_min_)};
  }

  void Polygon::move(point_t new_center)
  {
    try {
      isMoveCan(new_center.x, center_.x, new_center.y, center_.y);
      this->move(new_center.x - center_.x, new_center.y - center_.y);
    } catch (...) {
      throw std::logic_error("Polygon::move(point_t): Overflow");
    }
  }

  void Polygon::move(double x, double y)
  {
    try {
      Polygon res(vertexes_, size_);
      const point_t new_center = {x, y};
      for (size_t i = 0; i < size_; i++) {
        isMoveCan(res.vertexes_[i].x, new_center.x, res.vertexes_[i].y, new_center.y);
        res.vertexes_[i] += new_center;
      }
      res.center_ += new_center;
      x_max_ += new_center.x;
      x_min_ += new_center.x;
      y_max_ += new_center.y;
      y_min_ += new_center.y;
      std::swap(res.center_, center_);
      std::swap(res.vertexes_, vertexes_);
      std::swap(res.size_, size_);
    } catch (...) {
      throw std::logic_error("Polygon::move(double, double): Overflow");
    }
  }

  void Polygon::scale(double k)
  {
    try {
      isNotOverflow(k, k, umn);
      isNotOverflow(area_, k * k, umn);
      Polygon res(vertexes_, size_);
      for (size_t i = 0; i < size_; i++) {
        res.isCanScale(k, i);
        res.vertexes_[i]
            = {k * (res.vertexes_[i].x - center_.x) + center_.x, k * (res.vertexes_[i].y - center_.y) + center_.y};
      }
      x_max_ = k * (x_max_ - center_.x) + center_.x;
      x_min_ = k * (x_min_ - center_.x) + center_.x;
      y_max_ = k * (y_max_ - center_.y) + center_.y;
      y_min_ = k * (y_min_ - center_.y) + center_.y;
      area_ *= k * k;
      std::swap(res.center_, center_);
      std::swap(res.vertexes_, vertexes_);
      std::swap(res.size_, size_);
    } catch (...) {
      throw std::logic_error("Polygon::scale(double): Overflow");
    }
  }

  void Polygon::isCanScale(double k, size_t i) const
  {
    const point_t diff = center_ - vertexes_[i];
    isNotOverflow(diff.x, k, umn);
    isNotOverflow(diff.y, k, umn);
    isNotOverflow(diff.x * k, center_.x, slozh);
    isNotOverflow(diff.y * k, center_.y, slozh);
  }
}
