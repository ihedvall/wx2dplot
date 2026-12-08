/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>

namespace plot {

namespace formula_detail {
class Expression;
}

class FormulaError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class Formula {
 public:
  Formula() = default;

  [[nodiscard]] static Formula Parse(std::string_view expression);
  [[nodiscard]] double Evaluate(double x) const;
  [[nodiscard]] const std::string& GetExpression() const noexcept {
    return expression_;
  }

 private:
  std::shared_ptr<const formula_detail::Expression> root_;
  std::string expression_;
};

}  // namespace plot