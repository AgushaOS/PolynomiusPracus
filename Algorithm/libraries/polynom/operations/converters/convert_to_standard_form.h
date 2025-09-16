// |===========================================|
// |       Конвертер приведения полинома       |
// |===========================================|

#include "format_converters.h"

void convert_to_standard_form(Monomial* &polynom) {
  if (!polynom) {
    return;
  }

  Monomial* tmp = new Monomial(0, {});
  tmp->next = polynom;
  Monomial* prev = tmp;
  Monomial* cur = polynom;
  while (cur) {
    if (std::fabsl(cur->coef) < 1e-12) {
      prev->next = cur->next;
      delete cur;
      cur = prev->next;
    } else {
      prev = cur;
      cur = cur->next;
    }
  }
  polynom = tmp->next;
  delete tmp;
  if (!polynom) {
    return;
  }

  for (Monomial* m = polynom; m && m->next; m = m->next) {
    for (Monomial* n = m->next; n; n = n->next) {
      if (m->power < n->power) {
        std::swap(m->coef, n->coef);
        std::swap(m->power, n->power);
      }
    }
  }

  cur = polynom;
  while (cur && cur->next) {
    if (cur->power == cur->next->power) {
      cur->coef += cur->next->coef;

      Monomial* tmp = cur->next;
      cur->next = tmp->next;
      delete tmp;

      if (std::fabsl(cur->coef) < 1e-12) {
        if (cur == polynom) {
          Monomial* del = cur;
          polynom = cur->next;
          cur = polynom;
          delete del;
        } else {
          Monomial* findPrev = polynom;
          while (findPrev && findPrev->next != cur)
            findPrev = findPrev->next;
          if (findPrev) {
            findPrev->next = cur->next;
            delete cur;
            cur = findPrev->next;
          }
        }
      }
    } else {
      cur = cur->next;
    }
  }

  tmp = new Monomial(0, {});
  tmp->next = polynom;
  prev = tmp;
  cur = polynom;
  while (cur) {
    if (std::fabsl(cur->coef) < 1e-12) {
      prev->next = cur->next;
      delete cur;
      cur = prev->next;
    } else {
      prev = cur;
      cur = cur->next;
    }
  }
  polynom = tmp->next;
  delete tmp;
}
