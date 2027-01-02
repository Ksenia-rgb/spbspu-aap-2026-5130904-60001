#include "poly-shape.hpp"
#include "comp-shape.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace zahovaev {
  void PolyShape::add(Shape* fig, size_t id)
  {
    const rectangle_t rect = fig->getFrameRect();
    if (this->empty()) {
      CompShape::add(fig, id);
      x_max_ = rect.pos.x + rect.width/2;
      x_min_ = rect.pos.x - rect.width/2;
      y_max_ = rect.pos.y + rect.height/2;
      y_min_ = rect.pos.y - rect.height/2;
      area_ = fig->getArea();
      return;
    }
    CompShape::add(fig, id);
    area_ += fig->getArea();
    x_max_ = std::max(x_max_, rect.pos.x + rect.width/2);
    x_min_ = std::min(x_min_, rect.pos.x - rect.width/2);
    y_max_ = std::max(y_max_, rect.pos.y + rect.height/2);
    y_min_ = std::min(y_min_, rect.pos.y - rect.height/2);
  }

  void PolyShape::add(CompShape&& fig, size_t id)
  {
    if (fig.empty()) {
      return;
    }
    rectangle_t rect = fig.get(0)->getFrameRect();
    double area = 0;
    try {
      for (size_t i = 0; i < fig.size(); i++) {
        isNotOverflow(area, fig.get(i)->getArea(), slozh);
        area += fig.get(i)->getArea();
      }
    } catch (...) {
      throw std::logic_error("PolyShape::add(CompShape&&, size_t): Overflow");
    }
    double x_max = x_max_, y_max = y_max_, x_min= x_min_, y_min = y_min_;
    if (this->empty()) {
      x_max = rect.pos.x + rect.width/2;
      x_min = rect.pos.x - rect.width/2;
      y_max = rect.pos.y + rect.height/2;
      y_min = rect.pos.y - rect.height/2;
    }
    for (size_t i = 0; i < fig.size(); i++) {
      rect = fig.get(i)->getFrameRect();
      x_max = std::max(x_max, rect.pos.x + rect.width/2);
      x_min = std::min(x_min, rect.pos.x - rect.width/2);
      y_max = std::max(y_max, rect.pos.y + rect.height/2);
      y_min = std::min(y_min, rect.pos.y - rect.height/2);
    }
    CompShape::add(fig, id);
    x_max_ = x_max;
    y_max_ = y_max;
    x_min_ = x_min;
    y_min_ = y_min;
    area_ += area;
  }

  void PolyShape::remove(size_t id) noexcept
  {
    const rectangle_t rect = this->get(id)->getFrameRect();
    area_ -= this->get(id)->getArea();
    CompShape::remove(id);
    if (x_max_ == rect.pos.x + rect.width/2 || x_min_ == rect.pos.x - rect.width/2 || y_max_ == rect.pos.y + rect.height/2 || y_min_ == rect.pos.y - rect.height/2) {
      this->doFrameRect();
      return;
    }
  }

  PolyShape* PolyShape::clone() const
  {
    return new PolyShape(*this);
  }

  double PolyShape::getArea() const
  {
    return area_;
  }

  rectangle_t PolyShape::getFrameRect() const
  {
    try {
    isNotOverflow(x_max_, -x_min_, slozh);
    isNotOverflow(y_max_, -y_min_, slozh);
    } catch(...) {
      throw std::logic_error("PolyShape::getFrameRect(): Overflow");
    }
    return {{x_max_ /2 + x_min_/2, y_max_/2 + y_min_/2}, (x_max_ - x_min_), (y_max_ - y_min_)};
  }

  void PolyShape::move(point_t new_center)
  {
    if (new_center.x > std::numeric_limits<double>::max() - x_max_/2 || new_center.x < -std::numeric_limits<double>::max() + x_min_/2 || new_center.y > std::numeric_limits<double>::max() - y_max_/2 || new_center.y < -std::numeric_limits<double>::max() + y_min_/2) {
      throw std::logic_error("PolyShape::move(point_t): Overflow");
    }
    for (size_t i = 0; i < this->size(); i++) {
      point_t loc_new_center = {new_center.x + this->get(i)->getFrameRect().pos.x, new_center.y + this->get(i)->getFrameRect().pos.y};
      this->get(i)->move(loc_new_center);
    }
    x_max_ += new_center.x;
    x_min_ += new_center.x;
    y_max_ += new_center.y;
    y_min_ += new_center.y;
  }

  void PolyShape::move(double x, double y)
  {
    if (x_max_ > std::numeric_limits<double>::max() - x || x_min_ < -std::numeric_limits<double>::max() + x || y_max_ > std::numeric_limits<double>::max() - y || y_min_ < -std::numeric_limits<double>::max() + y) {
      throw std::logic_error("PolyShape::move(double, double): Overflow");
    }
    this->move(x + (x_max_/2 + x_min_/2), y + (y_max_/2 + y_min_/2));
  }

  void PolyShape::scale(double k)
  {
    try {
      isNotOverflow(k*k, area_, umn);
      isNotOverflow(k*(x_max_/2 - x_min_/2), x_max_/2 + x_min_/2, slozh);
      isNotOverflow(k*(y_max_/2 - y_min_/2), y_max_/2 + y_min_/2, slozh);
      isNotOverflow(-k*(x_max_/2 - x_min_/2), x_max_/2 + x_min_/2, slozh);
      isNotOverflow(-k*(y_max_/2 - y_min_/2), y_max_/2 + y_min_/2, slozh);
      area_*=k*k;
      double x_max = x_max_, y_max = y_max_, x_min= x_min_, y_min = y_min_;
      x_max = k*(x_max/2 - x_min/2) + x_max/2 + x_min/2;
      x_min= k*(x_min/2 - x_max/2) + x_max/2 + x_min/2;
      y_max = k*(y_max/2 - y_min/2) + y_max/2 + y_min/2;
      y_min_= k*(y_min/2 - y_max/2) + y_max/2 + y_min/2;
    x_max_ = x_max;
    y_max_ = y_max;
    x_min_ = x_min;
    y_min_ = y_min;
    } catch(...) {
      throw std::logic_error("PolyShape::scale(double): Overflow");
    }
    for (size_t i = 0; i < this->size(); i++) {
      this->get(i)->scale(k);
      this->get(i)->move((1-k) * (x_max_/2 + x_min_/2), (1-k)*(y_max_/2 + y_min_/2));
    }
  }

  void PolyShape::doFrameRect() noexcept
  {
    x_max_ = -std::numeric_limits<double>::max();
    x_min_ = std::numeric_limits<double>::max();
    y_max_ = x_max_;
    y_min_ = x_min_;
    for (size_t i = 0; i < this->size(); i++) {
      const rectangle_t loc_rect = this->get(i)->getFrameRect();
      x_max_ = std::max(x_max_, loc_rect.pos.x + loc_rect.width / 2);
      y_max_ = std::max(y_max_, loc_rect.pos.y + loc_rect.height / 2);
      x_min_ = std::min(x_min_, loc_rect.pos.x - loc_rect.width / 2);
      y_min_ = std::min(y_min_, loc_rect.pos.y - loc_rect.height / 2);
    }
  }
}
