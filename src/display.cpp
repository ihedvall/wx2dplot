/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/display.h"

#include <array>

namespace {
  constexpr std::array<std::string_view, 6> kDisplayTypeList = {
    "LinePlot", "Legend", "AlhaNumeric",
    "Project", "DataGrid", "Custom"
  };


}

namespace plot {

Display::Display(DisplayType type, wxWindow* window)
  : window_(window),
    display_type_(type) {
}

bool Display::operator==(const Display& display) const {

  if (display_type_ != display.display_type_) {
    return false;
  }
  if (name_ != display.name_) {
    return false;
  }
  if (pos_ != display.pos_) {
    return false;
  }
  if (size_ != display.size_) {
    return false;
  }
  return true;
}

void Display::SetDisplayTypeAsString(const std::string& type) {
  for (size_t index = 0; index < kDisplayTypeList.size(); ++index) {
    if (type == kDisplayTypeList[index]) {
      display_type_ = static_cast<DisplayType>(index);
      break;
    }
  }
}

const std::string_view& Display::GetDisplayTypeAsString() const {
  const auto index = static_cast<size_t>(display_type_);
  return index < kDisplayTypeList.size() ?
    kDisplayTypeList[static_cast<size_t>(display_type_)] :
    kDisplayTypeList.back();
}

} // plot