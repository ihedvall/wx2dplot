/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <variant>
#include <string>
#include <map>
#include <cstdint>

#include "plot/signalvalue.h"

namespace plot {

struct EnumScale {
  double offset = 0.0;
  double scale = 1.0;
};

class EnumConverter {
public:
  [[nodiscard]] bool IsActive() const;
 void SetDefaultValue(std::string default_value) {
    default_value_ = std::move(default_value);
  }
  void SetDefaultValue(const EnumScale& default_value) {
    default_value_ = default_value;
  }
  [[nodiscard]] bool HasDefaultValue() const;

  void ConvertValue(SignalValue& value, bool scale_value = false) const;

  void SetEnumMap(const std::map<int64_t, std::string>& enum_map);

 private:
  std::variant<std::monostate,std::string, EnumScale> default_value_;
  std::map<int64_t, std::string> enum_map_;

  void ConvertDefaultValue(SignalValue& result) const;
};

}  // namespace plot


