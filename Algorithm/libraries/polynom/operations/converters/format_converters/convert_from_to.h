// |===========================================|
// |     Различные конвертеры с указателями    |
// |===========================================|

#include "polynom_structure.h"
#include <sstream>

// |===========================================|
// |        Конвертер вектора в полином        |
// |===========================================|

Monomial* convert_vector_to_polynom(const std::vector<std::pair<long double, std::vector<int64_t>>> &arr) {
  std::vector<Monomial* > result;
  Monomial* last = nullptr;

  for (const auto &pair : arr) {
    Monomial* newMonomial = new Monomial(pair.first, pair.second);
    if (last != nullptr) {
      last->next = newMonomial;
    }
    result.emplace_back(newMonomial);
    last = newMonomial;
  }

  return (result.size() ? result[0] : nullptr);
}

// |===========================================|
// |           Копирование полиномов           |
// |===========================================|

Monomial* copy_monomials(Monomial* src) {
  if (!src)
    return nullptr;
  Monomial* head = new Monomial(src->coef, src->power);
  Monomial* tail = head;
  for (Monomial* cur = src->next; cur; cur = cur->next) {
    tail->next = new Monomial(cur->coef, cur->power);
    tail = tail->next;
  }
  return head;
}

// |===========================================|
// |    Конвертер вектора в нулевой полином    |
// |===========================================|

void convert_polynom_to_zero(Monomial* s) {
  while (s != nullptr) {
    auto tmp = s->next;
    delete s;
    s = tmp;
  }
}
