// |===========================================|
// |           Операции с полиномами           |
// |===========================================|

#include "converters.h"

// |===========================================|
// |             Операция сложения             |
// |===========================================|

Polynom* plus(Polynom* a, Polynom* b) {
  Monomial* pa = a ? a->first : nullptr;
  Monomial* pb = b ? b->first : nullptr;

  Monomial* head = nullptr;
  Monomial* tail = nullptr;

  while (pa || pb) {
    Monomial* node = nullptr;

    if (pa && (!pb || (pa->power > pb->power))) {
      node = new Monomial(pa->coef, pa->power);
      pa = pa->next;
    } else if (pb && (!pa || (pb->power > pa->power))) {
      node = new Monomial(pb->coef, pb->power);
      pb = pb->next;
    } else {
      long double c = pa->coef + pb->coef;
      if (std::fabsl(c) >= 1e-12) {
        node = new Monomial(c, pa->power);
      }
      pa = pa->next;
      pb = pb->next;
    }

    if (node) {
      if (!head) {
        head = node;
        tail = node;
      } else {
        tail->next = node;
        tail = node;
      }
    }
  }

  return new Polynom(head);
}

// |===========================================|
// |            Операция вычитания             |
// |===========================================|

Polynom* minus(Polynom* a, Polynom* b) {
  Monomial* pa = a ? a->first : nullptr;
  Monomial* pb = b ? b->first : nullptr;

  Monomial* head = nullptr;
  Monomial* tail = nullptr;

  while (pa || pb) {
    Monomial* node = nullptr;

    if (pa && (!pb || (pa->power > pb->power))) {
      node = new Monomial(pa->coef, pa->power);
      pa = pa->next;
    } else if (pb && (!pa || (pb->power > pa->power))) {
      node = new Monomial(-pb->coef, pb->power);
      pb = pb->next;
    } else {
      // одинаковые степени
      long double c = pa->coef - pb->coef;
      if (std::fabsl(c) >= 1e-12) {
        node = new Monomial(c, pa->power);
      }
      pa = pa->next;
      pb = pb->next;
    }

    if (node) {
      if (!head) {
        head = node;
        tail = node;
      } else {
        tail->next = node;
        tail = node;
      }
    }
  }

  return new Polynom(head);
}

// |===========================================|
// |            Операция умножения             |
// |===========================================|

Polynom* multiply(Polynom* a, Polynom* b) {
  if (!a || !a->first || !b || !b->first) {
    return new Polynom(nullptr);
  }

  Monomial* result = nullptr;

  for (Monomial* pa = a->first; pa; pa = pa->next) {
    for (Monomial* pb = b->first; pb; pb = pb->next) {
      std::vector<int64_t> new_power(pa->power.size());
      new_power = pa->power + pb->power;
      Monomial* node = new Monomial(pa->coef * pb->coef, new_power);

      if (!result) {
        result = node;
      } else {
        Monomial* cur = result;
        Monomial* prev = nullptr;
        while (cur && (cur->power > node->power)) {
          prev = cur;
          cur = cur->next;
        }
        if (cur && cur->power == node->power) {
          cur->coef += node->coef;
          if (std::fabsl(cur->coef) < 1e-12) {
            if (prev) {
              prev->next = cur->next;
            } else {
              result = cur->next;
            }
            delete cur;
          }
          delete node;
        } else {
          node->next = cur;
          if (prev) {
            prev->next = node;
          } else {
            result = node;
          }
        }
      }
    }
  }

  return new Polynom(result);
}

// |===========================================|
// |             Операция деления              |
// |===========================================|

void clean_polynom(Polynom* p) {
  if (!p) {
    return;
  }
  Monomial* cur = p->first;
  Monomial* prev = nullptr;
  while (cur) {
    if (std::fabsl(cur->coef) < 1e-12) {
      if (prev) {
        prev->next = cur->next;
      } else {
        p->first = cur->next;
      }
      Monomial* tmp = cur;
      cur = cur->next;
      delete tmp;
    } else {
      prev = cur;
      cur = cur->next;
    }
  }
}

Monomial* first_monomial(Polynom* p) {
  if (!p || !p->first)
    return nullptr;
  return p->first;
}

bool is_zero(Polynom* p) {
  return (!p || !p->first);
}

std::pair<Polynom*, Polynom*> divide(Polynom* a, Polynom* b) {
  if (!a || !a->first) {
    return {new Polynom(nullptr), new Polynom(nullptr)};
  }
  if (!b || !b->first) {
    return {nullptr, nullptr};
  }

  std::vector<int64_t> a_power_sum;
  for (Monomial* it = a->first; it; it = it->next) {
    if (a_power_sum.empty()) {
      a_power_sum = it->power;
    } else {
      a_power_sum = a_power_sum + it->power;
    }
  }
  std::vector<int64_t> b_power_sum;
  for (Monomial* it = b->first; it; it = it->next) {
    if (b_power_sum.empty()) {
      b_power_sum = it->power;
    } else {
      b_power_sum = b_power_sum + it->power;
    }
  }
  if (a_power_sum.size() != b_power_sum.size()) {
    return {nullptr, nullptr};
  }
  int32_t non_zero_count = 0;
  for (size_t i = 0; i < a_power_sum.size(); i++) {
    if (a_power_sum[i] != 0 || b_power_sum[i] != 0) {
      non_zero_count++;
    }
  }
  if (non_zero_count > 1) {
    return {nullptr, nullptr};
  }

  Polynom* R = new Polynom(copy_monomials(a->first));
  Polynom* Q = new Polynom(nullptr);
  Monomial* q_tail = nullptr;

  while (!is_zero(R)) {
    Monomial* r_top = first_monomial(R);
    Monomial* b_top = first_monomial(b);

    if (!r_top || !b_top)
      break;

    bool can_divide = true;
    for (size_t i = 0; i < r_top->power.size(); i++) {
      if (r_top->power[i] < b_top->power[i]) {
        can_divide = false;
        break;
      }
    }
    if (!can_divide)
      break;

    std::vector<int64_t> q_power(r_top->power.size());
    for (size_t i = 0; i < q_power.size(); i++) {
      q_power[i] = r_top->power[i] - b_top->power[i];
    }
    long double q_coef = r_top->coef / b_top->coef;
    Monomial* q_node = new Monomial(q_coef, q_power);

    if (!Q->first) {
      Q->first = q_node;
      q_tail = q_node;
    } else {
      q_tail->next = q_node;
      q_tail = q_node;
    }

    Polynom qb(q_node);
    Polynom* mult = multiply(&qb, b);
    Polynom* newR = minus(R, mult);

    delete mult;
    delete R;
    R = newR;

    clean_polynom(R);
  }

  return {Q, R};
}

// |===========================================|
// |         Операция диференцирования         |
// |===========================================|

Polynom* differentiate(Polynom* a, size_t id) {
  Monomial* res = nullptr;
  Monomial* tail = nullptr;

  for (Monomial* cur = a->first; cur; cur = cur->next) {
    if (cur->power[id] > 0) {
      std::vector<int64_t> new_power = cur->power;
      new_power[id]--;
      Monomial* node = new Monomial(cur->coef * cur->power[id], new_power);
      if (!res) {
        res = node;
        tail = node;
      } else {
        tail->next = node;
        tail = node;
      }
    }
  }

  return new Polynom(res);
}

// |===========================================|
// |      Операция подставления значения       |
// |===========================================|

long double get_point(Polynom* a, const std::vector<int64_t> &vars) {
  Monomial* b = a->first;

  if (!b) {
    return 0.0;
  }

  if (unique(b->power) == 1) {
    return b->coef;
  }

  long double result = 0;

  while (b != nullptr) {
    result += b->coef * total_multi(pow(vars, b->power));

    b = b->next;
  }

  return result;
}

// |===========================================|
// |         Операция получения корней         |
// |===========================================|

std::pair<bool, std::vector<int64_t>> get_roots(Polynom* a) {
  std::vector<int64_t> roots;
  if (!a || !a->first) {
    return {false, roots};
  }

  char id = 0;

  for (char c = 0; c < 256; c++) {
    if (a->first->power[c]) {
      id = c;
      break;
    }
  }

  Monomial* last = a->first;
  while (last->next) {
    last = last->next;
  }

  long double C = last->coef;
  if (std::fabsl(C) < 1e-12) {
    roots.push_back(0);
  }

  int64_t Ci = int64_t(C);

  for (int64_t i = 0; i * i <= std::abs(Ci); i++) {
    if (i == 0 || Ci % i == 0) {
      std::vector<int64_t> vars(256);

      vars[id] = i;

      if (std::fabsl(get_point(a, vars)) < 1e-12) {
        roots.push_back(i);
      }

      if (i != 0) {
        vars[id] = -i;
        if (std::fabsl(get_point(a, vars)) < 1e-12) {
          roots.push_back(-i);
        }
      }

      if (i != 0 && i * i != std::abs(Ci)) {
        vars[id] = Ci / i;
        if (std::fabsl(get_point(a, vars)) < 1e-12) {
          roots.push_back(Ci / i);
        }

        vars[id] = -Ci / i;
        if (std::fabsl(get_point(a, vars)) < 1e-12) {
          roots.push_back(-Ci / i);
        }
      }
    }
  }

  std::sort(roots.begin(), roots.end());
  return {true, roots};
}

// |===========================================|
// |      Удаление полинома под индексом       |
// |===========================================|

bool delete_polynom_at_index(Polynom* head, int64_t index) {
  if (head == nullptr) {
    return false;
  }

  if (index == 0) {
    Polynom* tmp = head;
    head = head->next;
    convert_polynom_to_zero(tmp->first);
    delete tmp;
    return true;
  }

  Polynom* current = head;
  Polynom* previous = nullptr;
  int64_t count = 0;

  while (current != nullptr && count < index) {
    previous = current;
    current = current->next;
    count++;
  }

  if (current == nullptr) {
    return false;
  }

  previous->next = current->next;
  convert_polynom_to_zero(current->first);
  delete current;

  return true;
}

// |===========================================|
// |      Получение полинома под индексом      |
// |===========================================|

Polynom* get_polynom_at_index(Polynom* head, int64_t index) {
  if (head == nullptr) {
    return nullptr;
  }

  Polynom* current = head;
  Polynom* previous = nullptr;
  int64_t count = 0;

  while (current != nullptr && count < index) {
    previous = current;
    current = current->next;
    count++;
  }

  if (current == nullptr) {
    return nullptr;
  }

  return current;
}

// |===========================================|
// |            Операция равенства             |
// |===========================================|

bool equal(Polynom* a, Polynom* b) {
  bool flag = 1;

  Monomial* A = a->first;
  Monomial* B = b->first;
  while (A != nullptr && B != nullptr) {
    flag &= (std::fabsl(A->coef - B->coef) < 1e-12 && A->power == B->power);
    A = A->next;
    B = B->next;
  }

  flag &= (A == nullptr && B == nullptr);

  return flag;
}
