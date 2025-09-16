// |===========================================|
// |           Структура мономиала             |
// |===========================================|

#include <vector>
#include <cstdint>

struct Monomial {
  long double coef;

  std::vector<int64_t> power;

  Monomial* next = nullptr;

  Monomial(long double tmp_coef, const std::vector<int64_t>& tmp_power) {
    coef = tmp_coef;
    power = tmp_power;
  }
};
