#include "libraries/polynom.h"
#include <string>
#include <sstream>

// |===========================================|
// |          Вспомогательная функция          |
// |===========================================|

char peek_nonspace(const std::string &s, size_t pos) {
  while (pos < s.size() && std::isspace((s[pos]))) {
    pos++;
  }
  return (pos < s.size() ? s[pos] : '\x00');
}

// |===========================================|
// |             Конечный Автомат              |
// |===========================================|

enum State {
  START,
  SIGNED,
  INT,
  DOT,
  FRAC,
  AFTER_TOKEN,
  VAR,
  POW,
  EXP,
  UNKNOWN
};

std::string state_to_string(State st) {
  switch (st) {
  case START:
    return "START";
  case SIGNED:
    return "SIGNED";
  case INT:
    return "INT";
  case DOT:
    return "DOT";
  case FRAC:
    return "FRAC";
  case AFTER_TOKEN:
    return "AFTER_TOKEN";
  case VAR:
    return "VAR";
  case POW:
    return "POW";
  case EXP:
    return "EXP";
  default:
    return "Unknown symbol";
  }
}

State char_to_state(char c) {
  if (std::isdigit(c)) {
    return INT;
  } else if (is_little_alpha(c)) {
    return VAR;
  } else if (c == '+' || c == '-') {
    return SIGNED;
  } else if (c == '.') {
    return DOT;
  } else if (c == '^') {
    return POW;
  } else if (std::isspace(c)) {
    return AFTER_TOKEN;
  } else {
    return UNKNOWN;
  }
}

bool check_on_errors(std::string &s, std::string& error) {
  State st = START;
  size_t i = 0;

  auto peek_nonspace = [](const std::string& str, size_t pos) {
    while (pos < str.size() && std::isspace(str[pos])) {
      pos++;
    }
    return (pos < str.size()) ? str[pos] : '\0';
  };

  while (i < s.size()) {
    char c = s[i];

    if (!(st == INT || st == DOT || st == FRAC || st == EXP)) {
      if (std::isspace(c)) {
        i++;
        continue;
      }
      c = s[i];
    }

    switch (st) {
    case START:
      if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (std::isdigit(c)) {
        st = INT;
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case SIGNED:
      if (std::isdigit(c)) {
        st = INT;
        i++;
      } else if (c == '.') {
        st = DOT;
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case INT:
      if (std::isdigit(c)) {
        i++;
      } else if (c == '.') {
        st = DOT;
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (std::isspace(c)) {
        char nxt = peek_nonspace(s, i + 1);
        if (nxt == '.' || std::isdigit(nxt)) {
          error += state_to_string(std::isdigit(nxt) ? INT : DOT) + " can't go after " + state_to_string(st);
          return false;
        }
        st = AFTER_TOKEN;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case DOT:
      if (std::isdigit(c)) {
        st = FRAC;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case FRAC:
      if (std::isdigit(c)) {
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (std::isspace(c)) {
        char nxt = peek_nonspace(s, i + 1);
        if (std::isdigit(nxt)) {
          error += state_to_string(INT) + " can't go after " + state_to_string(st);
          return false;
        }
        st = AFTER_TOKEN;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case AFTER_TOKEN:
      if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else if (std::isdigit(c) || c == '.') {
        error += state_to_string(std::isdigit(c) ? INT : DOT) + " can't go after " + state_to_string(st);
        return false;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case VAR:
      if (is_little_alpha(c)) {
        i++;
      } else if (c == '^') {
        st = POW;
        i++;
      } else if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (std::isspace(c)) {
        st = AFTER_TOKEN;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case POW:
      if (std::isdigit(c)) {
        st = EXP;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    case EXP:
      if (std::isdigit(c)) {
        i++;
      } else if (is_little_alpha(c)) {
        st = VAR;
        i++;
      } else if (c == '+' || c == '-') {
        st = SIGNED;
        i++;
      } else if (std::isspace(c)) {
        char nxt = peek_nonspace(s, i + 1);
        if (std::isdigit(nxt)) {
          error += state_to_string(INT) + " can't go after " + state_to_string(st);
          return false;
        }
        st = AFTER_TOKEN;
        i++;
      } else {
        error += state_to_string(char_to_state(c)) + " can't go after " + state_to_string(st);
        return false;
      }
      break;

    default:
      error += state_to_string(UNKNOWN) + " can't go after " + state_to_string(st);
      return false;
    }
  }

  std::string s2;
  for (char c : s) {
    if (!std::isspace(c)) {
      s2 += c;
    }
  }
  s = s2;

  if (s.empty()) {
    error = "Empty string";
    return false;
  }

  if (!(st == INT || st == FRAC || st == VAR || st == EXP || st == AFTER_TOKEN)) {
    error = "Can't finish on " + state_to_string(st);
    return false;
  }
  return (st == INT || st == FRAC || st == VAR || st == EXP || st == AFTER_TOKEN);
}

// |===========================================|
// |           Распарсивание строки            |
// |===========================================|

Monomial *parse_string(std::string &s) {
  std::string error;
  if (!check_on_errors(s, error)) {
    return nullptr;
  }

  size_t i = 0;

  std::vector<std::pair<long double, std::vector<int64_t>>> polynom;

  while (i < s.size()) {
    long double sign = 1;
    sign = (s[i] == '-' ? -1 : +1);
    i += (s[i] == '+' || s[i] == '-');

    long double coef = 0.0;
    bool flag = 0;
    size_t start = i;

    while (i < s.size() && (std::isdigit(s[i]) || s[i] == '.')) {
      i++;
      flag = 1;
    }

    coef = (flag ? std::stold(s.substr(start, i - start)) : 1.0) * sign;

    std::vector<int64_t> powers(256);

    while (i < s.size() && is_little_alpha(s[i])) {
      int32_t id = s[i];
      i++;
      int64_t power = 1;
      if (i < s.size() && s[i] == '^') {
        i++;
        size_t start_pow = i;
        while (i < s.size() && std::isdigit(s[i])) {
          i++;
        }
        power = std::stoull(s.substr(start_pow, i - start_pow));
      }
      powers[id] += power;
    }

    polynom.emplace_back(coef, powers);
  }

  Monomial *tmp = convert_vector_to_polynom(polynom);
  convert_to_standard_form(tmp);
  return tmp;
}

// |===========================================|
// |             Декод структуры               |
// |===========================================|

std::string polynom_to_string(Polynom *poly) {
  if (!poly || !poly->first) {
    return "0";
  }

  std::ostringstream out;
  Monomial *cur = poly->first;
  bool flag = 1;

  while (cur) {
    long double coef = cur->coef;
    const auto &p = cur->power;

    if (!flag) {
      out << (coef >= 0 ? "+" : "-");
    } else {
      if (coef < 0) {
        out << "-";
      }
      flag = 0;
    }

    long double absCoef = std::fabsl(coef);

    bool hasVars = std::any_of(p.begin(), p.end(), [](int64_t v) {
      return v > 0;
    });
    if (!hasVars) {
      out << absCoef;
    } else {
      if (absCoef != 1.0L) {
        out << absCoef;
      }
      for (char j = 0; j < p.size(); j++) {
        if (p[j] == 0) {
          continue;
        }
        out << j;
        if (p[j] != 1) {
          out << "^" << p[j];
        }
      }
    }

    cur = cur->next;
  }

  return out.str();
}
