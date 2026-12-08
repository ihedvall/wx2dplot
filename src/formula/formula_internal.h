/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <memory>
#include <string>

namespace plot::formula_detail {

class Expression {
 public:
  virtual ~Expression() = default;
  [[nodiscard]] virtual double Evaluate(double x) const = 0;
};

using ExpressionPtr = std::unique_ptr<Expression>;

enum class UnaryOperator {
  kPlus,
  kMinus,
  kNot,
  kBitwiseNot,
};

enum class BinaryOperator {
  kAdd,
  kSubtract,
  kMultiply,
  kDivide,
  kModulo,
  kLess,
  kLessEqual,
  kGreater,
  kGreaterEqual,
  kEqual,
  kNotEqual,
  kBitwiseAnd,
  kBitwiseOr,
  kBitwiseXor,
  kShiftLeft,
  kShiftRight,
  kLogicalAnd,
  kLogicalOr,
};

struct ParseContext {
  ExpressionPtr root;
  std::string error;
};

[[nodiscard]] ExpressionPtr MakeNumber(double value);
[[nodiscard]] ExpressionPtr MakeInput();
[[nodiscard]] ExpressionPtr MakeIdentifier(const char* name,
                                           std::string& error);
[[nodiscard]] ExpressionPtr MakeUnary(UnaryOperator op,
                                      ExpressionPtr operand);
[[nodiscard]] ExpressionPtr MakeBinary(BinaryOperator op,
                                       ExpressionPtr left,
                                       ExpressionPtr right);
[[nodiscard]] ExpressionPtr MakeConditional(ExpressionPtr condition,
                                            ExpressionPtr when_true,
                                            ExpressionPtr when_false);
[[nodiscard]] ExpressionPtr MakeFunction(const char* name,
                                          ExpressionPtr argument,
                                          std::string& error);
[[nodiscard]] ExpressionPtr MakeFunction(const char* name,
                                          ExpressionPtr first,
                                          ExpressionPtr second,
                                          std::string& error);

}  // namespace plot::formula_detail