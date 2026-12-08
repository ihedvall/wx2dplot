/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <string_view>

#include <wx/position.h>
#include <wx/gdicmn.h>
#include <wx/window.h>

namespace plot {

enum class DisplayType {
  kLinePlotDisplay = 0,
  kLegendDisplay,
  kAlphanumericDisplay,
  kProjectDisplay,
  kDataGridDisplay,
  kCustomDisplay,
};

class Display {
public:
  Display() = delete;
  explicit Display(DisplayType type, wxWindow* window);

  bool operator== (const Display& display) const;

  void SetDisplayType(DisplayType type) { display_type_ = type; }
  [[nodiscard]] DisplayType GetDisplayType() const { return display_type_; }
  void SetDisplayTypeAsString(const std::string& type);
  [[nodiscard]] const std::string_view& GetDisplayTypeAsString() const;

  void SetName(std::string name) { name_ = std::move(name); }
  [[nodiscard]] const std::string& GetName() const { return name_; }

  void SetPosition(const wxPosition& pos) { pos_ = pos; }
  [[nodiscard]] const wxPosition& GetPosition() const { return pos_; }

  void SetSize(const wxSize& size) { size_ = size; }
  [[nodiscard]] const wxSize& GetSize() const { return size_; }

  [[nodiscard]] wxWindow* GetWindow() const { return window_; }

private:
  wxWindow* window_ = nullptr;
  DisplayType display_type_ = DisplayType::kCustomDisplay;
  std::string name_;
  wxPosition pos_ ;
  wxSize size_;
};

}  // namespace plot


