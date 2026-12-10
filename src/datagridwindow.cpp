/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/datagridwindow.h"

#include <wx/sizer.h>

#include "plot/layer.h"

namespace plot {

DataGridWindow::DataGridWindow(wxWindow *parent, wxWindowID id)
    : LayerWindow( parent, id) {

  data_grid_display_ = new DataGridDisplay(this);
  auto* main_sizer = new wxBoxSizer(wxVERTICAL);
  main_sizer->Add(data_grid_display_, 1 , wxALL | wxGROW,0);
  SetSizer(main_sizer);
  wxPanel::Layout();
}

DataGridWindow::~DataGridWindow() {
  data_grid_display_ = nullptr;
}

void DataGridWindow::SetLayer(Layer* layer) {
  const Layer* old_layer = layer_;
  layer_ = layer;
  if (layer_ != nullptr && old_layer != layer_) {
    layer_->Bind(PROJECT_CHANGED, &DataGridWindow::OnProjectChanged,
      this);
  }

  if (data_grid_display_ != nullptr) {
    data_grid_display_->SetProject(layer_);
  }
}

void DataGridWindow::Redraw() const {
  if (data_grid_display_ != nullptr) {
    data_grid_display_->Redraw();
  }
}

// ReSharper disable once CppMemberFunctionMayBeConst
void DataGridWindow::OnProjectChanged(wxCommandEvent&) { // NOLINT(*-make-member-function-const)
  Redraw();
}

} // plot