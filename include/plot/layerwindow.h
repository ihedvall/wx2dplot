/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <map>

#include <wx/panel.h>

#include "plot/display.h"
#include "plot/project.h"

namespace plot {

using DisplayList = std::vector<Display>;

class LayerWindow : public wxPanel {
public:
  LayerWindow() = delete;
  LayerWindow(wxWindow *parent, wxWindowID id = wxID_ANY);

  void AddDisplay(Display display) {
    displays_.emplace_back(std::move(display));
  }

  [[nodiscard]] const DisplayList& Displays() const { return displays_; }

  virtual void SetProject(Project* project) = 0;
  virtual void Redraw() const = 0;
protected:
  Project* project_ = nullptr;
  DisplayList displays_;

};

}  // namespace plot

