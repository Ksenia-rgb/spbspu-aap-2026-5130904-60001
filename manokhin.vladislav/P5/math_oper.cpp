#include "math_oper.hpp"

double abs(double a) {
  return a < 0 ? -a : a;
}

double min(double a, double b) {
  return a < b ? a : b;
}

double max(double a, double b) {
  return a > b ? a : b;
}