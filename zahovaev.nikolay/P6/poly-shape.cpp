#include "poly-shape.hpp"
#include "comp-shape.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace zahovaev {
  void PolyShape::add(Shape* fig, size_t id)
  {
    CompShape::add(fig, id);
    const rectangle_t rect = fig->getFrameRect();
    if (this->empty()) {
      x_max_ = rect.pos.x + rect.width/2;
      x_min_ = rect.pos.x - rect.width/2;
      y_max_ = rect.pos.y + rect.height/2;
      y_min_ = rect.pos.y - rect.height/2;
      return;
    }
    x_max_ = std::max(x_max_, rect.pos.x + rect.width/2);
    x_min_ = std::min(x_min_, rect.pos.x - rect.width/2);
    y_max_ = std::max(y_max_, rect.pos.y + rect.height/2);
    y_min_ = std::min(y_min_, rect.pos.y - rect.height/2);
  }

  void PolyShape::add(CompShape&& fig, size_t id) noexcept
  {
    if (fig.empty()) {
      return;
    }
    rectangle_t rect = fig.get(0)->getFrameRect();
    if (this->empty()) {
      x_max_ = rect.pos.x + rect.width/2;
      x_min_ = rect.pos.x - rect.width/2;
      y_max_ = rect.pos.y + rect.height/2;
      y_min_ = rect.pos.y - rect.height/2;
    }
    for (size_t i = 1; i < fig.size(); i++) {
      rect = fig.get(i)->getFrameRect();
      x_max_ = std::max(x_max_, rect.pos.x + rect.width/2);
      x_min_ = std::min(x_min_, rect.pos.x - rect.width/2);
      y_max_ = std::max(y_max_, rect.pos.y + rect.height/2);
      y_min_ = std::min(y_min_, rect.pos.y - rect.height/2);
    }
    CompShape::add(fig, id);
  }

  void PolyShape::remove(size_t id) noexcept
  {
    const rectangle_t rect = this->get(id)->getFrameRect();
    if (x_max_ == rect.pos.x + rect.width/2 || x_min_ == rect.pos.x - rect.width/2 || y_max_ == rect.pos.y + rect.height || y_min_ == rect.pos.x - rect.height/2) {
      CompShape::remove(id);
      this->doFrameRect();
      return;
    }
    CompShape::remove(id);
  }

  PolyShape* PolyShape::clone() const
  {
    return new PolyShape(*this);
  }

  double PolyShape::getArea() const
  {
    double area = 0;
    try {
      for (size_t i = 0; i < this->size(); i++) {
        isNotOverflow(area, this->get(i)->getArea(), slozh);
        area+=this->get(i)->getArea();
      }
      return area;
    } catch(...) {
      throw std::logic_error("PolyShape::getArea(): Overflow");
    }
  }

  rectangle_t PolyShape::getFrameRect() const
  {
    try {
    isNotOverflow(x_max_, -x_min_, slozh);
    isNotOverflow(y_max_, -y_min_, slozh);
    } catch(...) {
      throw std::logic_error("PolyShape::getFrameRect(): Overflow");
    }
    return {{x_max_ /2 + x_min_/2, y_max_/2 + y_min_/2}, (x_max_ - x_min_)};
  }

  void PolyShape::move(point_t new_center)
  {
    if (x_max_ > std::numeric_limits<double>::max() - new_center.x || x_min_ < std::numeric_limits<double>::min() + new_center.x || y_max_ > std::numeric_limits<double>::max() - new_center.y || y_min_ < std::numeric_limits<double>::min() + new_center.y) {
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
    if (x_max_ > std::numeric_limits<double>::max() - x || x_min_ < std::numeric_limits<double>::min() + x || y_max_ > std::numeric_limits<double>::max() - y || y_min_ < std::numeric_limits<double>::min() + y) {
      throw std::logic_error("PolyShape::move(double, double): Overflow");
    }
    this->move(x + (x_max_/2 + x_min_/2), y + (y_max_/2 + y_min_/2));
  }

  void PolyShape::scale(double k)
  {
    try {
      isNotOverflow(k*(x_max_/2 - x_min_/2), x_max_/2 + x_min_/2, slozh);
      isNotOverflow(k*(y_max_/2 - y_min_/2), y_max_/2 + y_min_/2, slozh);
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
    x_max_ = std::numeric_limits<double>::min();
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
