/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <variant>
#include <string>
#include <cstdint>
#include <vector>
#include <type_traits>

#include "plot/plotlogstream.h"

namespace plot {

enum class SignalValueType {
  kUndefined = 0,
  kInt = 1,
  kUInt = 2,
  kFloat = 3,
  kString = 4,
  kByteArray = 6,
  kBoolean = 7,
};

using SignalValueVariant = std::variant<std::monostate, int64_t, uint64_t,
  double, std::string, std::vector<uint8_t>, bool>;

class SignalValue {
public:
  SignalValue() = default;
  explicit SignalValue(SignalValueType type);
  SignalValue(double value, double master_value, bool valid = true);
  SignalValue(const SignalValue& value);

  [[nodiscard]] bool IsNumber() const;

  SignalValue& operator= (const SignalValue& value);
  bool operator< (const SignalValue& value) const;


  void SetUpdated(bool updated) const { updated_ = updated; }
  [[nodiscard]] bool IsUpdated() const { return updated_; }

  void SetValid(bool valid) { valid_ = valid; }
  [[nodiscard]] bool IsValid() const;

  void SetDataType(SignalValueType type) { type_ = type; }
  [[nodiscard]] SignalValueType GetDataType() const { return type_; }

  template <typename T>
  void SetValue(T value);

  template <typename T>
  [[nodiscard]] T GetValue() const;

  void SetMasterValue(double value) { master_value_ = value; }
  [[nodiscard]] double GetMasterValue() const { return master_value_; }

  template<typename T>
  void SetValue(T value, double master_value, bool valid = true);

  template<typename T>
  [[nodiscard]] bool GetValue(T &value, double &master_value) const;

private:
  SignalValueType type_ = SignalValueType::kUndefined;
  mutable bool updated_ = false;
  bool valid_ = false; ///< Indicate if the value is valid or not.
  SignalValueVariant value_;  ///< Y-Value.
  double master_value_ = 0.0; ///< X-axis value
};



template <typename T>
T SignalValue::GetValue() const {
  if (const double* value_d = std::get_if<double>(&value_);
      value_d != nullptr) {
    return static_cast<T>(*value_d);
  }
  if (const int64_t* value_i = std::get_if<int64_t>(&value_);
      value_i != nullptr) {
    return static_cast<T>(*value_i);
  }
  if (const uint64_t* value_u = std::get_if<uint64_t>(&value_);
      value_u != nullptr) {
    return static_cast<T>(*value_u);
  }

  if (const std::string* value_s = std::get_if<std::string>(&value_);
      value_s != nullptr) {
    try {
      if (std::is_integral_v<T>) {
        return static_cast<T>(std::stoll(*value_s));
      }
      if (std::is_unsigned_v<T>) {
        return static_cast<T>(std::stoull(*value_s));
      }
      if (std::is_floating_point_v<T>) {
        return static_cast<T>(std::stod(*value_s));
      }
    } catch (const std::exception& err) {
      PLOT_ERROR() << "Invalid conversion from string to type. Type ID: "
        << typeid(T).name() << ", Error: " << err.what();
    }

  }
  /*
  if (const std::vector<uint8_t>* value_v =
      std::get_if<std::vector<uint8_t>>(&value_); value_v != nullptr) {
    return static_cast<T>(*value_v);
  }
  */
  if (const bool* value_b = std::get_if<bool>(&value_); value_b != nullptr) {
    return static_cast<T>(*value_b);
  }
  return {};
}

template <>
[[nodiscard]] std::string SignalValue::GetValue<std::string>() const;

template <>
[[nodiscard]] std::vector<uint8_t> SignalValue::GetValue<std::vector<uint8_t>>() const;

template <typename T>
void SignalValue::SetValue(T value) {
  valid_ = true;
  try {
    switch (type_) {
      case SignalValueType::kInt:
        value_ = static_cast<int64_t>(value);
        break;

      case SignalValueType::kUInt:
        value_ = static_cast<uint64_t>(value);
        break;

      case SignalValueType::kFloat:
        value_ = static_cast<double>(value);
        break;

      case SignalValueType::kByteArray:
      case SignalValueType::kString:
        value_ = std::move(value);
        break;

      case SignalValueType::kBoolean:
        value_ = static_cast<bool>(value);
        break;

      case SignalValueType::kUndefined:
      default:
        if (std::is_same_v<bool, T>) {
          type_ = SignalValueType::kBoolean;
          value_ = value;
        } else if (std::is_integral_v<T> && std::is_signed_v<T>) {
          type_ = SignalValueType::kInt;
          value_ = static_cast<int64_t>(value);
        } else if (std::is_integral_v<T> && std::is_unsigned_v<T>) {
          type_ = SignalValueType::kUInt;
          value_ = static_cast<uint64_t>(value);
        } else if (std::is_floating_point_v<T>) {
          type_ = SignalValueType::kFloat;
          value_ = static_cast<double>(value);
        } else if (std::is_same_v<std::string,T>) {
          type_ = SignalValueType::kString;
          value_ = std::move(value);
        } else if (std::is_same_v<std::vector<uint8_t>,T>) {
          type_ = SignalValueType::kByteArray;
          value_ = std::move(value);
        } else {
          value_ = value;
        }
        break;
    }
  } catch (const std::exception& err) {
    valid_ = false;
    PLOT_ERROR() << "Invalid value input. Error: " << err.what();
  }
}

template <>
void SignalValue::SetValue(std::string value);

template <>
void SignalValue::SetValue(const char* value);

template <>
void SignalValue::SetValue(std::vector<uint8_t> value);

template <typename T>
void SignalValue::SetValue(T value, double master_value, bool valid) {
  SetValue(value);
  master_value_ = master_value;
  valid_ = valid;
  updated_ = true;
}

template <typename T>
bool SignalValue::GetValue(T &value, double &master_value) const {
  value = GetValue<T>();
  master_value = master_value_;
  updated_ = false;
  return valid_;
}
} // namespace plot


