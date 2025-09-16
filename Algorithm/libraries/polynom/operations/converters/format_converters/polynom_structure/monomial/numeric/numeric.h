#pragma once
#include <cmath>
#include <algorithm>
#include <vector>

template <typename T1, typename T2, typename T3>
struct Tuple {
  T1 first;
  T2 second;
  T3 third;

  Tuple(T1 f, T2 s, T3 t) : first(f), second(s), third(t) {}

  T1 getFirst() const {
    return first;
  }
  T2 getSecond() const {
    return second;
  }
  T3 getThird() const {
    return third;
  }
};

template <typename to, typename from>
std::vector<to> convert(const std::vector<from> &vec) {
  std::vector<to> outvec;
  outvec.resize(vec.size());

  for (size_t i = 0; i < vec.size(); ++i) {
    outvec[i] = static_cast<to>(vec[i]);
  }

  return outvec;
}

// ABS
template <typename num>
num __abs(num in_num) {
  return (in_num < num(0) ? -in_num : in_num);
}

template <typename num>
std::vector<num> abs(const std::vector<num> &vec) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = __abs(vec[i]);
  }
  return temp;
}

// PLUS

template <typename num>
std::vector<num> operator+(const std::vector<num> &vl, const std::vector<num> &vr) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = (vl[i] + vr[i]);
  }

  return result;
}

template <typename num>
std::vector<num> operator+(const std::vector<num> &vec, const num &number) {
  std::vector<num> result;
  result.resize(vec.size());

  for (size_t i = 0; i < vec.size(); i++) {
    result[i] = (vec[i] + number);
  }

  return result;
}

// MINUS

template <typename num>
std::vector<num> operator-(const std::vector<num> &vl, const std::vector<num> &vr) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = (vl[i] - vr[i]);
  }

  return result;
}

template <typename num>
std::vector<num> operator-(const std::vector<num> &vec, const num &number) {
  std::vector<num> result;
  result.resize(vec.size());

  for (size_t i = 0; i < vec.size(); i++) {
    result[i] = (vec[i] - number);
  }

  return result;
}

// MULT

template <typename num>
std::vector<num> operator*(const std::vector<num> &vl, const std::vector<num> &vr) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = (vl[i] * vr[i]);
  }

  return result;
}

template <typename num>
std::vector<num> operator*(const std::vector<num> &vec, const num &number) {
  std::vector<num> result;
  result.resize(vec.size());

  for (size_t i = 0; i < vec.size(); i++) {
    result[i] = (vec[i] * number);
  }

  return result;
}

// DIV

template <typename num>
std::vector<num> operator/(const std::vector<num> &vl, const std::vector<num> &vr) {
  float eps = 1e-12;
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = (vl[i] / (vr[i] + eps));
  }

  return result;
}

template <typename num>
std::vector<num> operator/(const std::vector<num> &vec, const num &number) {
  long double eps = 1e-12;
  std::vector<num> result;
  result.resize(vec.size());

  for (size_t i = 0; i < vec.size(); i++) {
    result[i] = (vec[i] / (number + eps));
  }

  return result;
}

// SUM

template <typename num>
num sum(const std::vector<num> &vec) {
  num sum = 0;
  for (size_t i = 0; i < vec.size(); i++) {
    sum += vec[i];
  }
  return sum;
}

// MIN

template <typename num>
num min(const std::vector<num> &vec) {
  num min = vec[0];
  for (size_t i = 1; i < vec.size(); i++) {
    min = std::min(vec[i], min);
  }
  return min;
}

// MINIMUM

template <typename num>
std::vector<num> minimum(const std::vector<num> &vecl, const std::vector<num> &vecr) {
  std::vector<num> retvec;
  retvec.resize(vecl.size());
  for (size_t i = 0; i < vecl.size(); i++) {
    retvec[i] = std::min(vecl[i], vecr[i]);
  }
  return retvec;
}

template <typename num>
std::vector<num> minimum(const std::vector<num> &vecl, const num number) {
  std::vector<num> retvec;
  retvec.resize(vecl.size());
  for (size_t i = 0; i < vecl.size(); i++) {
    retvec[i] = std::min(vecl[i], number);
  }
  return retvec;
}

template <typename num>
std::vector<num> minimum(const num number, const std::vector<num> &vecl) {
  return minimum(vecl, number);
}

// MAX ловит даже в этом кодеке

template <typename num>
num max(const std::vector<num> &vec) {
  num max = vec[0];
  for (size_t i = 1; i < vec.size(); i++) {
    max = std::max(vec[i], max);
  }
  return max;
}

// MAXIMUM

template <typename num>
std::vector<num> maximum(const std::vector<num> &vecl, const std::vector<num> &vecr) {
  std::vector<num> retvec;
  retvec.resize(vecl.size());
  for (size_t i = 0; i < vecl.size(); i++) {
    retvec[i] = std::max(vecl[i], vecr[i]);
  }
  return retvec;
}

template <typename num>
std::vector<num> maximum(const std::vector<num> &vecl, const num number) {
  std::vector<num> retvec;
  retvec.resize(vecl.size());
  for (size_t i = 0; i < vecl.size(); i++) {
    retvec[i] = std::max(vecl[i], number);
  }
  return retvec;
}

template <typename num>
std::vector<num> maximum(const num number, const std::vector<num> &vecl) {
  return maximum(vecl, number);
}

// PTP

template <typename num>
num ptp(const std::vector<num> &vec) {
  return max(vec) - min(vec);
}

// NORMALIZE
template <typename num>
std::vector<num> normalize(const std::vector<num> &vec, float eps = 1e-12) {
  if (ptp(vec) == 0) {
    std::vector<num> temp(1, vec.size());
    if (vec.size() <= 0)
      return vec;
    else
      return temp / (double)vec.size();
  }
  return (vec - min(vec)) / (ptp(vec) + eps);
}

// ARANGE

template <typename num>
std::vector<num> arange(const num end) {
  std::vector<num> temp;
  temp.resize((size_t)(end));
  for (int i = 0; i < temp.size(); i++) {
    temp[i] = i;
  }
  return temp;
}

template <typename num>
std::vector<num> arange(const num start, const num end, num step = 1) {
  std::vector<num> temp;
  temp.resize((size_t)(end - start) / step);
  size_t idx = 0;
  for (size_t i = start; i < end; i += step) {
    temp[idx++] = i;
  }
  return temp;
}

// SQRT

template <typename num>
std::vector<num> sqrt(const std::vector<num> &vec) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = sqrt(vec[i]);
  }
  return temp;
}

// LOG

template <typename num>
std::vector<num> log10(const std::vector<num> &vec) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = log10(vec[i]);
  }
  return temp;
}

template <typename num>
std::vector<num> log(const std::vector<num> &vec, const num e = M_Ef64) {
  std::vector<num> temp;
  temp.resize(vec.size());
  num logbase = log(e);
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = log(vec[i]) / logbase;
  }
  return temp;
}

// ARCTAN

template <typename num>
std::vector<num> arctan(const std::vector<num> &vec) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = atan(vec[i]);
  }
  return temp;
}

// CLIP

template <typename num>
std::vector<num> clip(const std::vector<num> &vec, const num lower, const num upper) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = std::min(std::max(vec[i], lower), upper);
  }
  return temp;
}

// CONCATENATE

template <typename num>
std::vector<num> concatenate(const std::vector<num> &vl, const std::vector<num> &vr) {
  std::vector<num> result;
  result.resize(vl.size() + vr.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = vl[i];
  }
  for (size_t i = 0; i < vr.size(); i++) {
    result[vl.size() + i] = vr[i];
  }

  return result;
}

// LINSPACE

template <typename num>
std::vector<num> linspace(num start, num stop, size_t number = 50, bool endpoint = true) {
  if (number == 0) {
    return {};
  }

  if (number == 1) {
    return {start};
  }

  std::vector<num> result;
  result.resize(number);

  if (endpoint) {
    num step = (stop - start) / static_cast<num>(number - 1);
    for (size_t i = 0; i < number; ++i) {
      result[i] = (start + static_cast<num>(i) * step);
    }
  } else {
    num step = (stop - start) / static_cast<num>(number);
    for (size_t i = 0; i < number; ++i) {
      result[i] = (start + static_cast<num>(i) * step);
    }
  }

  return result;
}

// UNIQUE

template <typename num>
size_t unique(std::vector<num> v) {
  if (v.empty()) {
    return 0;
  }

  std::sort(v.begin(), v.end());

  num prev = v[0];
  size_t res = 1;

  for (size_t i = 1; i < v.size(); i++) {
    if (prev != v[i]) {
      res++;
    }
    prev = v[i];
  }

  return res;
}

// POWER

template <typename num>
std::vector<num> pow(const std::vector<num> &vl, const std::vector<num> &vr) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = pow(vl[i], vr[i]);
  }

  return result;
}

template <typename num>
std::vector<num> pow(const std::vector<num> &vl, const num number) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = pow(vl[i], number);
  }

  return result;
}

template <typename num>
std::vector<num> pow(const num number, const std::vector<num> &vl) {
  std::vector<num> result;
  result.resize(vl.size());

  for (size_t i = 0; i < vl.size(); i++) {
    result[i] = pow(number, vl[i]);
  }

  return result;
}

// MEAN

template <typename num>
num mean(const std::vector<num> &vec) {
  return sum(vec) / vec.size();
}

// EXP

template <typename num>
std::vector<num> exp(const std::vector<num> &vec) {
  std::vector<num> temp;
  temp.resize(vec.size());
  for (size_t i = 0; i < vec.size(); i++) {
    temp[i] = std::exp(vec[i]);
  }
  return temp;
}

// PROD

template <typename num>
num prod(const std::vector<num> &vec) {
  if (vec.empty()) {
    return num(1);
  }

  num result = num(1);
  for (size_t i = 0; i < vec.size(); i++) {
    result *= vec[i];
  }
  return result;
}

// TOTALIZATION SUM
template <typename num>
num total_sum(const std::vector<num> &vec) {
  num result = 0;

  for (const num &x : vec) {
    result += x;
  }

  return result;
}

// TOTALIZATION MULTIPLACTION
template <typename num>
num total_multi(const std::vector<num> &vec) {
  num result = 1;

  for (const num &x : vec) {
    result *= x;
  }

  return result;
}

// STD

template <typename num>
double _std(const std::vector<num> &vec, bool ddof = false) {
  if (vec.empty()) {
    return 0.0;
  }

  if (vec.size() == 1) {
    return 0.0;
  }

  double mean_val = mean(vec);

  double sum_sq = 0.0;
  for (size_t i = 0; i < vec.size(); ++i) {
    double deviation = static_cast<double>(vec[i]) - mean_val;
    sum_sq += deviation * deviation;
  }

  double variance;
  if (ddof) {
    variance = sum_sq / (vec.size() - 1);
  } else {
    variance = sum_sq / vec.size();
  }

  return std::sqrt(variance);
}

// IS LITTLE ALPHA
bool is_little_alpha(char c) {
  return ('a' <= c && c <= 'z');
}

// IS BIG ALPHA
bool is_big_alpha(char c) {
  return ('A' <= c && c <= 'Z');
}