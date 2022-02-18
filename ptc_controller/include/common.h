#pragma once
#include <algorithm>
#include <cassert>

#define ARRAY_SIZE(a)                               \
  ((sizeof(a) / sizeof(*(a))) /                     \
  static_cast<size_t>(!(sizeof(a) % sizeof(*(a)))))

namespace std {
template<typename T>
inline const T& clamp(const T& x, const T& lo, const T& hi) {
  return std::max<T>(std::min<T>(x, hi), lo);
}
}


inline double range_map(double x, double x_lo, double x_hi, double y_lo, double y_hi) {
  assert(x_lo < x_hi);
  assert(y_lo <= y_hi);
  assert(x_lo <= x && x <= x_hi);
  double y = y_lo + ((y_hi - y_lo) / (x_hi - x_lo)) * (x - x_lo);
  return y;
}

