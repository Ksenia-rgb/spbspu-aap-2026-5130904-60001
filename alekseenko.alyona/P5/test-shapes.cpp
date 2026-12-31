#define BOOST_TEST_MODULE ShapesTests
#include <boost/test/included/unit_test.hpp>

#include <stdexcept>

#include <base-types.hpp>
#include <rectangle.hpp>
#include <shape-utils.hpp>
#include <square.hpp>
#include <triangle.hpp>

namespace {
  const double epsilon = 1e-9;

  void expectFrame(const alekseenko::Shape & shape, double width, double height, double x, double y)
  {
    const alekseenko::rectangle_t frame = shape.getFrameRect();
    BOOST_CHECK_SMALL(frame.width - width, epsilon);
    BOOST_CHECK_SMALL(frame.height - height, epsilon);
    BOOST_CHECK_SMALL(frame.pos.x - x, epsilon);
    BOOST_CHECK_SMALL(frame.pos.y - y, epsilon);
  }
}

BOOST_AUTO_TEST_CASE(rectangle_basic_operations)
{
  alekseenko::Rectangle rectangle({1.0, 2.0}, 4.0, 3.0);
  BOOST_CHECK_SMALL(rectangle.getArea() - 12.0, epsilon);
  expectFrame(rectangle, 4.0, 3.0, 1.0, 2.0);
  rectangle.move({0.0, 0.0});
  expectFrame(rectangle, 4.0, 3.0, 0.0, 0.0);
  rectangle.move(1.5, -1.0);
  expectFrame(rectangle, 4.0, 3.0, 1.5, -1.0);
  rectangle.scale(2.0);
  expectFrame(rectangle, 8.0, 6.0, 1.5, -1.0);
  BOOST_CHECK_SMALL(rectangle.getArea() - 48.0, epsilon);
}

BOOST_AUTO_TEST_CASE(rectangle_invalid_arguments)
{
  BOOST_CHECK_THROW(alekseenko::Rectangle({0.0, 0.0}, 0.0, 1.0), std::invalid_argument);
  BOOST_CHECK_THROW(alekseenko::Rectangle({0.0, 0.0}, 1.0, -1.0), std::invalid_argument);
  alekseenko::Rectangle rectangle({0.0, 0.0}, 1.0, 1.0);
  BOOST_CHECK_THROW(rectangle.scale(0.0), std::invalid_argument);
  BOOST_CHECK_THROW(rectangle.scale(-2.0), std::invalid_argument);
  expectFrame(rectangle, 1.0, 1.0, 0.0, 0.0);
}

BOOST_AUTO_TEST_CASE(square_basic_operations)
{
  alekseenko::Square square({-1.0, 1.0}, 2.0);
  BOOST_CHECK_SMALL(square.getArea() - 4.0, epsilon);
  expectFrame(square, 2.0, 2.0, -1.0, 1.0);
  square.move({3.0, 3.0});
  expectFrame(square, 2.0, 2.0, 3.0, 3.0);
  square.move(-1.0, 1.0);
  expectFrame(square, 2.0, 2.0, 2.0, 4.0);
  square.scale(0.5);
  expectFrame(square, 1.0, 1.0, 2.0, 4.0);
}

BOOST_AUTO_TEST_CASE(square_invalid_arguments)
{
  BOOST_CHECK_THROW(alekseenko::Square({0.0, 0.0}, 0.0), std::invalid_argument);
  alekseenko::Square square({0.0, 0.0}, 1.0);
  BOOST_CHECK_THROW(square.scale(-1.0), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(triangle_basic_operations)
{
  alekseenko::Triangle triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
  BOOST_CHECK_SMALL(triangle.getArea() - 6.0, epsilon);
  expectFrame(triangle, 4.0, 3.0, 2.0, 1.5);
  triangle.move(1.0, 1.0);
  expectFrame(triangle, 4.0, 3.0, 3.0, 2.5);
  triangle.scale(2.0);
  BOOST_CHECK_SMALL(triangle.getArea() - 24.0, epsilon);
  expectFrame(triangle, 8.0, 6.0, 11.0 / 3.0, 3.0);
}

BOOST_AUTO_TEST_CASE(triangle_moves_its_centroid)
{
  alekseenko::Triangle triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
  triangle.move({0.0, 0.0});
  expectFrame(triangle, 4.0, 3.0, 2.0 - (4.0 / 3.0), 1.5 - 1.0);
}

BOOST_AUTO_TEST_CASE(triangle_invalid_arguments)
{
  BOOST_CHECK_THROW(alekseenko::Triangle({0.0, 0.0}, {1.0, 1.0}, {2.0, 2.0}), std::invalid_argument);
  alekseenko::Triangle triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
  BOOST_CHECK_THROW(triangle.scale(0.0), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(scale_about_point_for_rectangle)
{
  alekseenko::Rectangle rectangle({1.0, 1.0}, 2.0, 2.0);
  alekseenko::scaleAbout(rectangle, {0.0, 0.0}, 2.0);
  expectFrame(rectangle, 4.0, 4.0, 2.0, 2.0);
}

BOOST_AUTO_TEST_CASE(scale_about_point_for_triangle)
{
  alekseenko::Triangle triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
  alekseenko::scaleAbout(triangle, {1.0, 1.0}, 2.0);
  expectFrame(triangle, 8.0, 6.0, 3.0, 2.0);
}

BOOST_AUTO_TEST_CASE(scale_about_point_with_invalid_factor_keeps_shape)
{
  alekseenko::Square square({1.0, 1.0}, 2.0);
  BOOST_CHECK_THROW(alekseenko::scaleAbout(square, {5.0, 5.0}, -1.0), std::invalid_argument);
  expectFrame(square, 2.0, 2.0, 1.0, 1.0);
}
