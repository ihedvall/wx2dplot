/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/alphanumericwindow.h"

#include <wx/sizer.h>

#include "plot/layer.h"

namespace plot {
AlphaNumericWindow::AlphaNumericWindow(wxWindow *parent, wxWindowID id)
    : LayerWindow( parent, id) {

  alphanumeric_display_ = new AlphaNumericDisplay(this);
  master_display_ = new MasterDisplay(this);

  auto* main_sizer = new wxBoxSizer(wxVERTICAL);
  main_sizer->Add(alphanumeric_display_, 1 ,
    wxALL | wxGROW,0);
  main_sizer->Add(master_display_, 0 , wxALL | wxGROW,0);
  SetSizer(main_sizer);
  wxPanel::Layout();
}

void AlphaNumericWindow::SetLayer(Layer* layer) {
  const Layer* old_layer = layer_;
  layer_ = layer;
  if (layer_ != nullptr && old_layer != layer_) {
    layer_->Bind(PROJECT_CHANGED, &AlphaNumericWindow::OnProjectChanged,
      this);
  }

  if (alphanumeric_display_ != nullptr) {
    alphanumeric_display_->SetProject(layer_);
  }
  if (master_display_ != nullptr) {
    master_display_->SetProject(layer_);
  }
}


void AlphaNumericWindow::Redraw() const {
  if (alphanumeric_display_ != nullptr) {
    alphanumeric_display_->Redraw();
  }

  if (master_display_ != nullptr) {
    master_display_->Redraw();
  }
}
// ReSharper disable once CppMemberFunctionMayBeConst
void AlphaNumericWindow::OnProjectChanged(wxCommandEvent&) { // NOLINT(*-make-member-function-const)
  Redraw();
}
} // plot