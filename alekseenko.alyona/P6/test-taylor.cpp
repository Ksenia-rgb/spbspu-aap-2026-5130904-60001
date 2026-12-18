#define BOOST_TEST_MODULE TaylorArsinhTests
#include <boost/test/included/unit_test.hpp>

#include <cmath>
#include <stdexcept>

#include <taylor.hpp>

namespace {
  const double tight = 1e-10;

  void checkArsinh(double x)
  {
    const double expected = alekseenko::standardArsinh(x);
    const double actual = alekseenko::taylorArsinh(x, 100, 1e-12);
    BOOST_CHECK_SMALL(actual - expected, tight);
  }
}

BOOST_AUTO_TEST_CASE(arsinh_at_zero)
{
  BOOST_CHECK_SMALL(alekseenko::taylorArsinh(0.0, 10, 1e-6), tight);
}

BOOST_AUTO_TEST_CASE(arsinh_matches_standard)
{
  checkArsinh(-0.5);
  checkArsinh(-0.3);
  checkArsinh(0.1);
  checkArsinh(0.3);
  checkArsinh(0.5);
}

BOOST_AUTO_TEST_CASE(arsinh_odd_symmetry)
{
  const double a = alekseenko::taylorArsinh(0.4, 100, 1e-12);
  const double b = alekseenko::taylorArsinh(-0.4, 100, 1e-12);
  BOOST_CHECK_SMALL(a + b, tight);
}

BOOST_AUTO_TEST_CASE(arsinh_zero_terms_throws)
{
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(0.5, 0, 1e-6), std::exception);
}

BOOST_AUTO_TEST_CASE(arsinh_too_few_terms_throws)
{
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(0.5, 1, 1e-12), std::exception);
}

BOOST_AUTO_TEST_CASE(arsinh_outside_radius_throws)
{
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(2.0, 10, 1e-6), std::exception);
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(-2.0, 10, 1e-6), std::exception);
}

BOOST_AUTO_TEST_CASE(arsinh_non_positive_error_throws)
{
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(0.5, 10, 0.0), std::invalid_argument);
  BOOST_CHECK_THROW(alekseenko::taylorArsinh(0.5, 10, -1.0), std::invalid_argument);
}
