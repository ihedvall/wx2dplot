/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#include "plot/formula.h"

#include <cmath>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

bool CheckNear(std::string_view expression, double actual, double expected) {
  if (std::abs(actual - expected) <= 1e-10) {
    return true;
  }
  std::cerr << expression << " expected " << expected << ", got " << actual
            << '\n';
  return false;
}

bool CheckThrows(std::string_view expression) {
  try {
    static_cast<void>(plot::Formula::Parse(expression));
  } catch (const plot::FormulaError&) {
    return true;
  }
  std::cerr << "Expected formula error for: " << expression << '\n';
  return false;
}

bool CheckEvaluationThrows(std::string_view expression, double x) {
  try {
    static_cast<void>(plot::Formula::Parse(expression).Evaluate(x));
  } catch (const plot::FormulaError&) {
    return true;
  }
  std::cerr << "Expected evaluation error for: " << expression << '\n';
  return false;
}

}  // namespace

int main() {
  bool passed = true;
  const auto check = [&passed](std::string_view expression, double x,
                               double expected) {
    passed = CheckNear(expression, plot::Formula::Parse(expression).Evaluate(x),
                       expected) &&
             passed;
  };

  check("1 + 2 * 3", 0.0, 7.0);
  check("(1 + 2) * 3", 0.0, 9.0);
  check("2 * X + 1", 3.0, 7.0);
  check("2 * X + 1", -1.0, -1.0);
  check("sin(PI / 2) + pow(2, 3)", 0.0, 9.0);
  check("sqrt(9) + max(2, 4) + min(5, 1)", 0.0, 8.0);
  check("5 > 3 && 2 <= 2", 0.0, 1.0);
  check("1 | 2 & 4", 0.0, 1.0);
  check("((6 & 3) | (1 << 2)) ^ 2", 0.0, 4.0);
  check("-8 >> 1", 0.0, -4.0);
  check("X > 0 ? sqrt(X) : -X", 4.0, 2.0);
  check("X > 0 ? sqrt(X) : -X", -4.0, 4.0);
  check("1 || (1.5 & 1)", 0.0, 1.0);
  check("0 && (1.5 & 1)", 0.0, 0.0);
  check("TRUE ? E : PI", 0.0, std::exp(1.0));

  const auto repeated = plot::Formula::Parse("X * X + 1");
  passed = CheckNear("repeat 2", repeated.Evaluate(2.0), 5.0) && passed;
  passed = CheckNear("repeat 3", repeated.Evaluate(3.0), 10.0) && passed;
  const auto copied = repeated;
  passed = CheckNear("copy", copied.Evaluate(4.0), 17.0) && passed;

  for (const auto expression : std::vector<std::string_view>{
           "", "X +", "unknown + 1", "unknown(2)", "pow(1)", "1 2",
           "(1 + 2"}) {
    passed = CheckThrows(expression) && passed;
  }
  passed = CheckEvaluationThrows("1.5 & 1", 0.0) && passed;
  passed = CheckEvaluationThrows("1 << 64", 0.0) && passed;

  plot::Formula empty;
  try {
    static_cast<void>(empty.Evaluate(0.0));
    std::cerr << "Expected formula error for empty formula\n";
    passed = false;
  } catch (const plot::FormulaError&) {
  }

  return passed ? 0 : 1;
}