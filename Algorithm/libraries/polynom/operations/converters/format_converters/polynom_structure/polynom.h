// |===========================================|
// |           Структура полиномама            |
// |===========================================|

#include "monomial.h"

struct Polynom {
  Polynom *next = nullptr;

  Monomial *first = nullptr;

  Polynom(Monomial *polynom) {
    first = polynom;
  }
};
