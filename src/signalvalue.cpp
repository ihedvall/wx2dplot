/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#include "plot/signalvalue.h"

#include <iomanip>
#include <locale>
#include <sstream>
#include <limits>

namespace plot {

SignalValue::SignalValue(SignalValueType type) : type_(type) {
  switch (type_) {
    case SignalValueType::kInt:
      value_ = 0LL;
      break;

    case SignalValueType::kUInt:
      value_ = 0ULL;
      break;

    case SignalValueType::kFloat:
      value_ = 0.0;
      break;

    case SignalValueType::kString:
      value_ = std::string();
      break;

    case SignalValueType::kByteArray:
      value_ = std::vector<uint8_t>();
      break;

    case SignalValueType::kBoolean:
      value_ = false;
      break;

    case SignalValueType::kUndefined:
    default:
      break;
  }
}

SignalValue::SignalValue(double value, double master_value, bool valid) {
  type_ = SignalValueType::kFloat;
  SetValue(value, master_value, valid);
}


SignalValue::SignalValue(const SignalValue& value) :
type_(value.type_),
updated_(true),
valid_(value.valid_),
value_(value.value_),
master_value_(value.master_value_)
{
}

bool SignalValue::IsNumber() const {
  switch (type_) {
    case SignalValueType::kBoolean:
    case SignalValueType::kInt:
    case SignalValueType::kUInt:
    case SignalValueType::kFloat:
      return true;
    default:
      break;;
  }
  return false;
}

SignalValue& SignalValue::operator=(const SignalValue& value) {
 if (this == &value) {
  return *this;
 }
 type_ = value.type_;
 valid_ = value.valid_;
 value_ = value.value_;
 master_value_ = value.master_value_;
 updated_ = true;
 return *this;
}

bool SignalValue::operator<(const SignalValue& value) const {
  try {
    return value_ < value.value_;
  } catch (const std::exception&) {
  }
  return false;
}
bool SignalValue::IsValid() const {
  return valid_;
}

template <>
std::string SignalValue::GetValue<std::string>() const {
  if (const std::string* value_s = std::get_if<std::string>(&value_);
    value_s != nullptr) {
    return *value_s;
  }

  if (const double* value_d = std::get_if<double>(&value_);
      value_d != nullptr) {
    std::ostringstream temp;
    temp.imbue(std::locale::classic());
    temp << std::setprecision(std::numeric_limits<double>::digits10)
         << *value_d;
    return temp.str();
  }

  if (const int64_t* value_i = std::get_if<int64_t>(&value_);
      value_i != nullptr) {
    return std::to_string(*value_i);
  }

  if (const uint64_t* value_u = std::get_if<uint64_t>(&value_);
      value_u != nullptr) {
    return std::to_string(*value_u);
  }

  if (const std::vector<uint8_t>* value_v =
      std::get_if<std::vector<uint8_t>>(&value_); value_v != nullptr) {
    std::ostringstream temp;
    temp.imbue(std::locale::classic());

    size_t count = 0;
    for (const uint8_t val : *value_v) {
      if (count > 0 && (count % 4) == 0) {
        temp << " ";
      }
      temp << std::setfill('0') << std::setw(2) << std::hex << std::uppercase;
      const int val_int = static_cast<int>(val);

      temp << val_int;
      ++count;
    }
    return temp.str();
  }

  if (const bool* value_b = std::get_if<bool>(&value_); value_b != nullptr) {
    return *value_b ? "True" : "False";
  }
  return {};
}
template <>
std::vector<uint8_t> SignalValue::GetValue<std::vector<uint8_t>>() const {
  if (const std::vector<uint8_t>* value_v =
    std::get_if<std::vector<uint8_t>>(&value_); value_v != nullptr) {
    return *value_v;
  }

  if (const std::string* value_s =  std::get_if<std::string>(&value_);
      value_s != nullptr) {
    try {
      return std::vector<uint8_t>(value_s->cbegin(), value_s->cend());
    } catch (const std::exception&) {
    }
  }
  return {};
}

template <>
void SignalValue::SetValue(std::string value) {
  valid_ = true;
  try {
    switch (type_) {
      case SignalValueType::kInt:
        value_ = std::stoll(value);
        break;

      case SignalValueType::kUInt:
        value_ = std::stoull(value);
        break;

      case SignalValueType::kFloat:
        value_ = std::stod(value);
        break;

      case SignalValueType::kString:
        value_ = std::move(value);
        break;

      case SignalValueType::kByteArray: {
        try {
          std::vector<uint8_t> temp;
          temp.resize(value.size());
          std::copy(value.cbegin(), value.cend(), temp.begin());
          value_ = std::move(temp);
        } catch (const std::exception& ) {
          value_ = std::vector<uint8_t>();
        }
        break;
      }

      case SignalValueType::kBoolean:
        if (value.empty()) {
          value_ = false;
        } else {
          switch (value[0]) {
            case 't':
            case 'T':
            case '1':
            case 'Y':
            case 'y':
              value_ = true;
              break;
            default:
              value_ = false;
              break;
          }
        }
        break;

      case SignalValueType::kUndefined:
        type_ = SignalValueType::kString;
        value_ = std::move(value);
        break;

      default:
        valid_ = false;
        break;
    }
  } catch (const std::exception& err) {
    valid_ = false;
    PLOT_ERROR() << "Failed to set string value. Error: " << err.what();
  }
}

template <>
void SignalValue::SetValue(const char* value) {
  std::string temp = value != nullptr ? std::string(value) : std::string();
  SetValue(temp);
}

template <>
void SignalValue::SetValue(std::vector<uint8_t> value) {
  valid_ = true;
  try {
    switch (type_) {
      case SignalValueType::kByteArray:
        value_ = std::move(value);
        break;

      case SignalValueType::kUndefined:
        type_ = SignalValueType::kByteArray;
        value_ = std::move(value);
        break;

      default:
        valid_ = false;
        break;
    }
  } catch (const std::exception& err) {
    valid_ = false;
    PLOT_ERROR() << "Failed to set byte array value. Error: " << err.what();
  }
}

} // plot