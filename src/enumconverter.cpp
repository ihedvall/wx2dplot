/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/enumconverter.h"

namespace plot {

bool EnumConverter::IsActive() const {
  return HasDefaultValue() || !enum_map_.empty();
}

bool EnumConverter::HasDefaultValue() const {
  const size_t index = default_value_.index();
  return index != std::variant_npos && index > 0;
}

void EnumConverter::ConvertValue(SignalValue& value, bool scale_value) const {
  if (!value.IsNumber() || !value.IsValid()) {
    return;
  }
  scale_value = scale_value &&
                std::holds_alternative<EnumScale>(default_value_);
  const auto index = value.GetValue<int64_t>();
  const auto itr = enum_map_.find(index);
  if (itr != enum_map_.cend() && !scale_value) {
    value.SetValid(true);
    value.SetDataType(SignalValueType::kString);
    value.SetValue(itr->second);
  } else {
    ConvertDefaultValue(value);
  }

}

void EnumConverter::SetEnumMap(const std::map<int64_t, std::string>& enum_map) {
  enum_map_ = enum_map;
}

void EnumConverter::ConvertDefaultValue(SignalValue& result) const {
 if (const std::string* def_s =   std::get_if<std::string>(&default_value_);
     def_s != nullptr) {
  result.SetValid(true);
  result.SetDataType(SignalValueType::kString);
  result.SetValue(*def_s);
 } else if (const EnumScale* def_e = std::get_if<EnumScale>(&default_value_);
            def_e != nullptr) {
   const auto input  = result.GetValue<double>();
   const double value = def_e->offset + (def_e->scale *input);
   result.SetValid(true);
   result.SetDataType(SignalValueType::kFloat);
   result.SetValue(value);
 } else {
   result.SetValid(false);
 }
}

} // plot