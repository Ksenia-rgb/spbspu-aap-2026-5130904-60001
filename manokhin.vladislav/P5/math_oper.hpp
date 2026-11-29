#ifndef MATH_OPER_HPP
#define MATH_OPER_HPP

constexpr double PI = 3.14159265358979323846;

namespace manokhin {
  double abs(double a);
  double min(double a, double b);
  double max(double a, double b);
  double pythagoras(double a, double b);
  double tan(double angle);
  double sinus(double angle);
  double pow(double a, int power);
  double cosinus(const double angle);
  double fact(const int n);
  double sqrt(const double a);
}
#endif
