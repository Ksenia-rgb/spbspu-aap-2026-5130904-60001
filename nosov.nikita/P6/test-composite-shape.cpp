#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "composite-shape-utils.hpp"
#include "composite-shape.hpp"
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"

namespace nosov
{
  template< class Action >
  void expectOutOfRange(Action action)
  {
    bool caught = false;
    try
    {
      action();
    }
    catch (const std::out_of_range&)
    {
      caught = true;
    }
    assert(caught);
  }

  class FailingShape: public Shape
  {
  public:
    static int alive;
    static int copies_left;
    FailingShape();
    ~FailingShape() override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    Rectangle rectangle_;
  };

  void testContainer();
  void testExceptions();
  void testGeometry();
}

int nosov::FailingShape::alive = 0;
int nosov::FailingShape::copies_left = 0;

nosov::FailingShape::FailingShape():
  rectangle_({0.0, 0.0}, 1.0, 1.0)
{
  ++alive;
}

nosov::FailingShape::~FailingShape()
{
  --alive;
}

double nosov::FailingShape::getArea() const
{
  return rectangle_.getArea();
}

nosov::rectangle_t nosov::FailingShape::getFrameRect() const
{
  return rectangle_.getFrameRect();
}

void nosov::FailingShape::move(const point_t& pos)
{
  rectangle_.move(pos);
}

void nosov::FailingShape::move(double dx, double dy)
{
  rectangle_.move(dx, dy);
}

void nosov::FailingShape::scale(double k)
{
  rectangle_.scale(k);
}

nosov::Shape* nosov::FailingShape::clone() const
{
  if (copies_left == 0)
  {
    throw std::runtime_error("Clone failed");
  }
  --copies_left;
  return new FailingShape();
}

void nosov::testContainer()
{
  CompositeShape shapes;
  const CompositeShape& view = shapes;
  static_assert(std::is_same< decltype(view.get(0)), const Shape& >::value, "Const get");
  static_assert(std::is_same< decltype(view.at(0)), const Shape& >::value, "Const at");
  static_assert(std::is_same< decltype(view.first()), const Shape& >::value, "Const first");
  static_assert(std::is_same< decltype(view.last()), const Shape& >::value, "Const last");
  static_assert(std::is_same< decltype(view.data()), const Shape* const* >::value, "Const data");
  static_assert(std::is_nothrow_move_constructible< CompositeShape >::value, "Move construction");
  static_assert(std::is_nothrow_move_assignable< CompositeShape >::value, "Move assignment");
  assert(shapes.empty() && shapes.size() == 0 && shapes.data() == nullptr);
  expectOutOfRange(
      [&shapes]()
      {
        shapes.at(0);
      });
  expectOutOfRange(
      [&view]()
      {
        view.at(0);
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.first();
      });
  expectOutOfRange(
      [&view]()
      {
        view.first();
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.last();
      });
  expectOutOfRange(
      [&view]()
      {
        view.last();
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.remove(0);
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.dropFirst();
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.dropLast();
      });

  const double width = 4.0;
  const double height = 6.0;
  Rectangle rectangle({0.0, 0.0}, width, height);
  const Ellipse ellipse({2.0, 3.0}, 2.0, 3.0);
  const Rectangle small({5.0, 5.0}, 2.0, 4.0);
  const double rectangle_area = rectangle.getArea();
  const double small_area = small.getArea();
  expectOutOfRange(
      [&shapes, &rectangle]()
      {
        shapes.add(1, rectangle);
      });
  shapes.append(rectangle);
  shapes.preappend(ellipse);
  shapes.add(1, small);
  assert(shapes.size() == 3);
  assert(dynamic_cast< const Ellipse* >(&view.first()) != nullptr);
  assert(view.at(1).getArea() == small_area && view.last().getArea() == rectangle_area);
  assert(&view.get(0) == &view.first() && &shapes.get(2) == &shapes.last());
  assert(&shapes.first() != &ellipse && &shapes.last() != &rectangle);
  const double factor = 2.0;
  rectangle.scale(factor);
  assert(shapes.last().getArea() == rectangle_area);
  expectOutOfRange(
      [&shapes]()
      {
        shapes.at(shapes.size());
      });
  expectOutOfRange(
      [&view]()
      {
        view.at(view.size());
      });
  expectOutOfRange(
      [&shapes]()
      {
        shapes.remove(shapes.size());
      });

  CompositeShape copy(shapes);
  assert(copy.size() == shapes.size());
  assert(dynamic_cast< Ellipse* >(&copy.first()) != nullptr);
  const point_t offset{10.0, 20.0};
  copy.last().move(offset.x, offset.y);
  assert(shapes.last().getFrameRect().pos.x == 0.0);
  assert(copy.last().getFrameRect().pos.x == offset.x);
  CompositeShape assigned;
  assigned.append(rectangle);
  assigned = shapes;
  assert(assigned.size() == 3 && &assigned.first() != &shapes.first());
  CompositeShape& same = assigned;
  assigned = same;
  assert(assigned.size() == 3);
  const Shape* const first = &copy.first();
  CompositeShape moved(std::move(copy));
  assert(copy.empty() && copy.data() == nullptr && &moved.first() == first);
  copy.append(rectangle);
  assert(copy.size() == 1);
  assigned = std::move(moved);
  assert(moved.empty() && moved.data() == nullptr && &assigned.first() == first);
  assigned = std::move(same);
  assert(assigned.size() == 3);
  assigned.append(assigned.first());
  assert(assigned.size() == 4 && &assigned.first() != &assigned.last());
  assigned.remove(1);
  assert(assigned.at(1).getArea() == rectangle_area);
  assigned.dropFirst();
  assigned.dropLast();
  assert(assigned.size() == 1 && assigned.first().getArea() == rectangle_area);
  assigned.dropLast();
  assert(assigned.empty() && assigned.data() == nullptr);
  assigned.clear();
  shapes.clear();
  shapes.clear();
  assigned = shapes;
  const CompositeShape empty_copy(shapes);
  assert(assigned.empty() && empty_copy.empty());
}

void nosov::testExceptions()
{
  assert(FailingShape::alive == 0);
  {
    const FailingShape shape;
    CompositeShape source;
    const int source_size = 3;
    FailingShape::copies_left = source_size;
    source.append(shape);
    source.append(shape);
    source.append(shape);
    assert(FailingShape::alive == 4);
    bool caught = false;
    FailingShape::copies_left = 1;
    try
    {
      const CompositeShape copy(source);
    }
    catch (const std::runtime_error&)
    {
      caught = true;
    }
    assert(caught && FailingShape::alive == 4 && source.size() == 3);

    CompositeShape destination;
    const Rectangle rectangle({0.0, 0.0}, 2.0, 4.0);
    destination.append(rectangle);
    const Shape* const original = &destination.first();
    caught = false;
    FailingShape::copies_left = 1;
    try
    {
      destination = source;
    }
    catch (const std::runtime_error&)
    {
      caught = true;
    }
    assert(caught && FailingShape::alive == 4);
    assert(destination.size() == 1 && &destination.first() == original);
    caught = false;
    FailingShape::copies_left = 0;
    try
    {
      destination.add(0, shape);
    }
    catch (const std::runtime_error&)
    {
      caught = true;
    }
    assert(caught && FailingShape::alive == 4);
    assert(destination.size() == 1 && &destination.first() == original);
    source.remove(1);
    assert(FailingShape::alive == 3);
    source.clear();
    assert(FailingShape::alive == 1);
  }
  assert(FailingShape::alive == 0);
}

void nosov::testGeometry()
{
  const Rectangle rectangle({0.0, 0.0}, 4.0, 6.0);
  const Ellipse ellipse({2.0, 3.0}, 2.0, 3.0);
  const Rectangle small({5.0, 5.0}, 2.0, 4.0);
  CompositeShape shapes;
  shapes.append(rectangle);
  shapes.append(ellipse);
  shapes.append(small);
  const rectangle_t before = getFrameRect(shapes);
  const rectangle_t expected_before{8.0, 10.0, {2.0, 2.0}};
  assert(before.width == expected_before.width && before.height == expected_before.height);
  assert(before.pos.x == expected_before.pos.x && before.pos.y == expected_before.pos.y);
  const point_t pivot{1.0, -2.0};
  const double factor = 2.0;
  scaleShapes(shapes, pivot, factor);
  const rectangle_t after = getFrameRect(shapes);
  const rectangle_t expected_after{16.0, 20.0, {3.0, 6.0}};
  assert(after.width == expected_after.width && after.height == expected_after.height);
  assert(after.pos.x == expected_after.pos.x && after.pos.y == expected_after.pos.y);
  const point_t expected_center{-1.0, 2.0};
  const double area_factor = factor * factor;
  const double first_area = rectangle.getArea() * area_factor;
  assert(shapes.first().getArea() == first_area);
  assert(shapes.first().getFrameRect().pos.x == expected_center.x);
  assert(shapes.first().getFrameRect().pos.y == expected_center.y);
  assert(shapes.last().getArea() == small.getArea() * area_factor);
  const double tolerance = 1e-10;
  assert(std::abs(shapes.at(1).getArea() - ellipse.getArea() * area_factor) < tolerance);
  const double invalid[]
      = {0.0, -1.0, std::numeric_limits< double >::infinity(), std::numeric_limits< double >::quiet_NaN()};
  for (const double k : invalid)
  {
    bool caught = false;
    try
    {
      scaleShapes(shapes, {0.0, 0.0}, k);
    }
    catch (const std::invalid_argument&)
    {
      caught = true;
    }
    assert(caught && shapes.first().getArea() == first_area);
  }
  bool caught = false;
  try
  {
    const CompositeShape empty;
    getFrameRect(empty);
  }
  catch (const std::invalid_argument&)
  {
    caught = true;
  }
  assert(caught);
}

int main()
{
  nosov::testContainer();
  nosov::testExceptions();
  nosov::testGeometry();
}
