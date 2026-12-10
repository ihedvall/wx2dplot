/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/layerwindow.h"

#include "plot/layer.h"

namespace plot {

LayerWindow::LayerWindow(wxWindow* parent, wxWindowID id)
  : wxPanel(parent, id) {
}
size_t LayerWindow::GetLayerIndex() const {
  return layer_ != nullptr ? layer_->GetIndex() : 0;
}
} // plot