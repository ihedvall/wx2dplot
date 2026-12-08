/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "plot/layerwindow.h"
#include "plot/project.h"
#include "plot/alphanumericdisplay.h"
#include "plot/masterdisplay.h"

namespace plot {

class AlphaNumericWindow : public LayerWindow {
public:
  AlphaNumericWindow() = delete;
  AlphaNumericWindow(wxWindow *parent, wxWindowID id = wxID_ANY);

  void SetProject(Project* project) override;
  void Redraw() const override;
protected:
  void OnProjectChanged(wxCommandEvent& event);
private:
  AlphaNumericDisplay* alphanumeric_display_ = nullptr;
  MasterDisplay* master_display_ = nullptr;

};

}  // namespace plot


