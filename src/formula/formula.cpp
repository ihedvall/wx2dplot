/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#include "plot/formula.h"

#include <bit>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <limits>
#include <memory>
#include <string>
#include <utility>

#include "formula_internal.h"
#include "formula_parser.hpp"

using yyscan_t = void*;
struct yy_buffer_state;
using YY_BUFFER_STATE = yy_buffer_state*;

int yylex_init(yyscan_t* scanner);
int yylex_destroy(yyscan_t scanner);
YY_BUFFER_STATE yy_scan_bytes(const char* bytes, int length,
                              yyscan_t scanner);
void yy_delete_buffer(YY_BUFFER_STATE buffer, yyscan_t scanner);

namespace plot::formula_detail {
namespace {

[[nodiscard]] int64_t ToInteger(double value);

class NumberExpression final : public Expression {
 public:
  explicit NumberExpression(double value) : value_(value) {}
  [[nodiscard]] double Evaluate(double) const override { return value_; }

 private:
  double value_;
};

class InputExpression final : public Expression {
 public:
  [[nodiscard]] double Evaluate(double x) const override { return x; }
};

class UnaryExpression final : public Expression {
 public:
  UnaryExpression(UnaryOperator op, ExpressionPtr operand)
      : op_(op), operand_(std::move(operand)) {}

  [[nodiscard]] double Evaluate(double x) const override {
    const double value = operand_->Evaluate(x);
    switch (op_) {
      case UnaryOperator::kPlus:
        return value;
      case UnaryOperator::kMinus:
        return -value;
      case UnaryOperator::kNot:
        return value == 0.0 ? 1.0 : 0.0;
      case UnaryOperator::kBitwiseNot: {
        const auto integer = ToInteger(value);
        return static_cast<double>(std::bit_cast<int64_t>(~std::bit_cast<uint64_t>(integer)));
      }
    }
    return 0.0;
  }

 private:
  UnaryOperator op_;
  ExpressionPtr operand_;
};

class BinaryExpression final : public Expression {
 public:
  BinaryExpression(BinaryOperator op, ExpressionPtr left, ExpressionPtr right)
      : op_(op), left_(std::move(left)), right_(std::move(right)) {}

  [[nodiscard]] double Evaluate(double x) const override {
    const double left = left_->Evaluate(x);
    if (op_ == BinaryOperator::kLogicalAnd && left == 0.0) {
      return 0.0;
    }
    if (op_ == BinaryOperator::kLogicalOr && left != 0.0) {
      return 1.0;
    }
    const double right = right_->Evaluate(x);
    switch (op_) {
      case BinaryOperator::kAdd:
        return left + right;
      case BinaryOperator::kSubtract:
        return left - right;
      case BinaryOperator::kMultiply:
        return left * right;
      case BinaryOperator::kDivide:
        return left / right;
      case BinaryOperator::kModulo:
        return std::fmod(left, right);
      case BinaryOperator::kLess:
        return left < right ? 1.0 : 0.0;
      case BinaryOperator::kLessEqual:
        return left <= right ? 1.0 : 0.0;
      case BinaryOperator::kGreater:
        return left > right ? 1.0 : 0.0;
      case BinaryOperator::kGreaterEqual:
        return left >= right ? 1.0 : 0.0;
      case BinaryOperator::kEqual:
        return left == right ? 1.0 : 0.0;
      case BinaryOperator::kNotEqual:
        return left != right ? 1.0 : 0.0;
      case BinaryOperator::kBitwiseAnd:
        return static_cast<double>(ToInteger(left) & ToInteger(right));
      case BinaryOperator::kBitwiseOr:
        return static_cast<double>(ToInteger(left) | ToInteger(right));
      case BinaryOperator::kBitwiseXor:
        return static_cast<double>(ToInteger(left) ^ ToInteger(right));
      case BinaryOperator::kShiftLeft: {
        const auto shift = ToShift(right);
        const auto bits = std::bit_cast<uint64_t>(ToInteger(left));
        return static_cast<double>(std::bit_cast<int64_t>(bits << shift));
      }
      case BinaryOperator::kShiftRight: {
        const auto shift = ToShift(right);
        return static_cast<double>(ToInteger(left) >> shift);
      }
      case BinaryOperator::kLogicalAnd:
        return right == 0.0 ? 0.0 : 1.0;
      case BinaryOperator::kLogicalOr:
        return right == 0.0 ? 0.0 : 1.0;
    }
    return 0.0;
  }

 private:
  BinaryOperator op_;
  ExpressionPtr left_;
  ExpressionPtr right_;
};

class ConditionalExpression final : public Expression {
 public:
  ConditionalExpression(ExpressionPtr condition, ExpressionPtr when_true,
                        ExpressionPtr when_false)
      : condition_(std::move(condition)),
        when_true_(std::move(when_true)),
        when_false_(std::move(when_false)) {}

  [[nodiscard]] double Evaluate(double x) const override {
    return condition_->Evaluate(x) != 0.0 ? when_true_->Evaluate(x)
                                          : when_false_->Evaluate(x);
  }

 private:
  ExpressionPtr condition_;
  ExpressionPtr when_true_;
  ExpressionPtr when_false_;
};

enum class UnaryFunction {
  kAbs,
  kAcos,
  kAsin,
  kAtan,
  kCeil,
  kCos,
  kCosh,
  kExp,
  kFloor,
  kLog,
  kLog10,
  kRound,
  kSin,
  kSinh,
  kSqrt,
  kTan,
  kTanh,
  kTrunc,
};

enum class BinaryFunction { kAtan2, kFmod, kMax, kMin, kPow };

class UnaryFunctionExpression final : public Expression {
 public:
  UnaryFunctionExpression(UnaryFunction function, ExpressionPtr argument)
      : function_(function), argument_(std::move(argument)) {}

  [[nodiscard]] double Evaluate(double x) const override {
    const double value = argument_->Evaluate(x);
    switch (function_) {
      case UnaryFunction::kAbs:
        return std::fabs(value);
      case UnaryFunction::kAcos:
        return std::acos(value);
      case UnaryFunction::kAsin:
        return std::asin(value);
      case UnaryFunction::kAtan:
        return std::atan(value);
      case UnaryFunction::kCeil:
        return std::ceil(value);
      case UnaryFunction::kCos:
        return std::cos(value);
      case UnaryFunction::kCosh:
        return std::cosh(value);
      case UnaryFunction::kExp:
        return std::exp(value);
      case UnaryFunction::kFloor:
        return std::floor(value);
      case UnaryFunction::kLog:
        return std::log(value);
      case UnaryFunction::kLog10:
        return std::log10(value);
      case UnaryFunction::kRound:
        return std::round(value);
      case UnaryFunction::kSin:
        return std::sin(value);
      case UnaryFunction::kSinh:
        return std::sinh(value);
      case UnaryFunction::kSqrt:
        return std::sqrt(value);
      case UnaryFunction::kTan:
        return std::tan(value);
      case UnaryFunction::kTanh:
        return std::tanh(value);
      case UnaryFunction::kTrunc:
        return std::trunc(value);
    }
    return 0.0;
  }

 private:
  UnaryFunction function_;
  ExpressionPtr argument_;
};

class BinaryFunctionExpression final : public Expression {
 public:
  BinaryFunctionExpression(BinaryFunction function, ExpressionPtr first,
                           ExpressionPtr second)
      : function_(function),
        first_(std::move(first)),
        second_(std::move(second)) {}

  [[nodiscard]] double Evaluate(double x) const override {
    const double first = first_->Evaluate(x);
    const double second = second_->Evaluate(x);
    switch (function_) {
      case BinaryFunction::kAtan2:
        return std::atan2(first, second);
      case BinaryFunction::kFmod:
        return std::fmod(first, second);
      case BinaryFunction::kMax:
        return std::fmax(first, second);
      case BinaryFunction::kMin:
        return std::fmin(first, second);
      case BinaryFunction::kPow:
        return std::pow(first, second);
    }
    return 0.0;
  }

 private:
  BinaryFunction function_;
  ExpressionPtr first_;
  ExpressionPtr second_;
};

[[nodiscard]] int64_t ToInteger(double value) {
  constexpr double kInt64Min = -0x1p63;
  constexpr double kInt64MaxExclusive = 0x1p63;
  if (!std::isfinite(value) || std::trunc(value) != value ||
      value < kInt64Min || value >= kInt64MaxExclusive) {
    throw FormulaError("Bitwise operators require an integer in the int64 range");
  }
  return static_cast<int64_t>(value);
}

[[nodiscard]] unsigned int ToShift(double value) {
  const int64_t shift = ToInteger(value);
  if (shift < 0 || shift >= 64) {
    throw FormulaError("Shift count must be between 0 and 63");
  }
  return static_cast<unsigned int>(shift);
}

[[nodiscard]] std::string Lowercase(const char* text) {
  std::string result(text == nullptr ? "" : text);
  for (auto& ch : result) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  return result;
}

}  // namespace

ExpressionPtr MakeNumber(double value) {
  return std::make_unique<NumberExpression>(value);
}

ExpressionPtr MakeInput() { return std::make_unique<InputExpression>(); }

ExpressionPtr MakeIdentifier(const char* name, std::string& error) {
  const auto identifier = Lowercase(name);
  if (identifier == "x") {
    return MakeInput();
  }
  if (identifier == "pi") {
    return MakeNumber(std::acos(-1.0));
  }
  if (identifier == "e") {
    return MakeNumber(std::exp(1.0));
  }
  if (identifier == "true") {
    return MakeNumber(1.0);
  }
  if (identifier == "false") {
    return MakeNumber(0.0);
  }
  error = "Unsupported identifier: " + std::string(name == nullptr ? "" : name);
  return {};
}

ExpressionPtr MakeUnary(UnaryOperator op, ExpressionPtr operand) {
  return std::make_unique<UnaryExpression>(op, std::move(operand));
}

ExpressionPtr MakeBinary(BinaryOperator op, ExpressionPtr left,
                         ExpressionPtr right) {
  return std::make_unique<BinaryExpression>(op, std::move(left),
                                            std::move(right));
}

ExpressionPtr MakeConditional(ExpressionPtr condition,
                              ExpressionPtr when_true,
                              ExpressionPtr when_false) {
  return std::make_unique<ConditionalExpression>(
      std::move(condition), std::move(when_true), std::move(when_false));
}

ExpressionPtr MakeFunction(const char* name, ExpressionPtr argument,
                           std::string& error) {
  const auto function = Lowercase(name);
  const auto make = [&argument](UnaryFunction op) -> ExpressionPtr {
    return std::make_unique<UnaryFunctionExpression>(op, std::move(argument));
  };
  if (function == "abs" || function == "fabs") return make(UnaryFunction::kAbs);
  if (function == "acos") return make(UnaryFunction::kAcos);
  if (function == "asin") return make(UnaryFunction::kAsin);
  if (function == "atan") return make(UnaryFunction::kAtan);
  if (function == "ceil") return make(UnaryFunction::kCeil);
  if (function == "cos") return make(UnaryFunction::kCos);
  if (function == "cosh") return make(UnaryFunction::kCosh);
  if (function == "exp") return make(UnaryFunction::kExp);
  if (function == "floor") return make(UnaryFunction::kFloor);
  if (function == "log" || function == "ln") return make(UnaryFunction::kLog);
  if (function == "log10") return make(UnaryFunction::kLog10);
  if (function == "round") return make(UnaryFunction::kRound);
  if (function == "sin") return make(UnaryFunction::kSin);
  if (function == "sinh") return make(UnaryFunction::kSinh);
  if (function == "sqrt") return make(UnaryFunction::kSqrt);
  if (function == "tan") return make(UnaryFunction::kTan);
  if (function == "tanh") return make(UnaryFunction::kTanh);
  if (function == "trunc") return make(UnaryFunction::kTrunc);
  error = "Unsupported function or argument count: " +
          std::string(name == nullptr ? "" : name);
  return {};
}

ExpressionPtr MakeFunction(const char* name, ExpressionPtr first,
                           ExpressionPtr second, std::string& error) {
  const auto function = Lowercase(name);
  BinaryFunction op{};
  if (function == "atan2") {
    op = BinaryFunction::kAtan2;
  } else if (function == "fmod") {
    op = BinaryFunction::kFmod;
  } else if (function == "max" || function == "fmax") {
    op = BinaryFunction::kMax;
  } else if (function == "min" || function == "fmin") {
    op = BinaryFunction::kMin;
  } else if (function == "pow") {
    op = BinaryFunction::kPow;
  } else {
    error = "Unsupported function or argument count: " +
            std::string(name == nullptr ? "" : name);
    return {};
  }
  return std::make_unique<BinaryFunctionExpression>(
      op, std::move(first), std::move(second));
}

}  // namespace plot::formula_detail

namespace plot {
namespace {

class ScannerGuard {
 public:
  ScannerGuard() {
    if (yylex_init(&scanner_) != 0) {
      throw FormulaError("Failed to initialize the formula lexer");
    }
  }
  ~ScannerGuard() {
    if (buffer_ != nullptr) {
      yy_delete_buffer(buffer_, scanner_);
    }
    if (scanner_ != nullptr) {
      yylex_destroy(scanner_);
    }
  }
  ScannerGuard(const ScannerGuard&) = delete;
  ScannerGuard& operator=(const ScannerGuard&) = delete;

  void SetInput(const std::string& input) {
    buffer_ = yy_scan_bytes(input.data(), static_cast<int>(input.size()), scanner_);
    if (buffer_ == nullptr) {
      throw FormulaError("Failed to allocate formula lexer input");
    }
  }
  [[nodiscard]] yyscan_t Get() const { return scanner_; }

 private:
  yyscan_t scanner_ = nullptr;
  YY_BUFFER_STATE buffer_ = nullptr;
};

}  // namespace

Formula Formula::Parse(std::string_view expression) {
  if (expression.size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
    throw FormulaError("Formula is too long");
  }
  if (expression.find('\0') != std::string_view::npos) {
    throw FormulaError("Formula contains a null character");
  }

  const std::string input(expression);
  formula_detail::ParseContext context;
  ScannerGuard scanner;
  scanner.SetInput(input);
  const int result = yyparse(scanner.Get(), context);
  if (result != 0 || !context.root) {
    const std::string message = context.error.empty()
                                    ? "Invalid formula"
                                    : context.error;
    throw FormulaError(message + ": " + input);
  }

  Formula formula;
  formula.root_ = std::shared_ptr<const formula_detail::Expression>(
      context.root.release());
  formula.expression_ = input;
  return formula;
}

double Formula::Evaluate(double x) const {
  if (!root_) {
    throw FormulaError("Cannot evaluate an empty formula");
  }
  return root_->Evaluate(x);
}

}  // namespace plot