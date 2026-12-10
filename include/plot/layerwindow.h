/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <wx/panel.h>

#include "plot/display.h"


namespace plot {

using DisplayList = std::vector<Display>;

class Layer;
class LayerWindow : public wxPanel {
public:
  LayerWindow() = delete;
  LayerWindow(wxWindow *parent, wxWindowID id = wxID_ANY);

  void AddDisplay(Display display) {
    displays_.emplace_back(std::move(display));
  }

  [[nodiscard]] const DisplayList& Displays() const { return displays_; }

  virtual void SetLayer(Layer* layer) = 0;
  [[nodiscard]] Layer* GetLayer() const { return layer_; }

  [[nodiscard]] size_t GetLayerIndex() const;

  virtual void Redraw() const = 0;
protected:
  Layer* layer_ = nullptr;
  DisplayList displays_;

};

}  // namespace plot

