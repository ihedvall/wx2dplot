/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "plot/layerwindow.h"
#include "plot/project.h"
#include "plot/datagriddisplay.h"

namespace plot {

class DataGridWindow : public LayerWindow {
public:
  DataGridWindow() = delete;
  DataGridWindow(wxWindow *parent, wxWindowID id = wxID_ANY);
  ~DataGridWindow() override;
  void SetProject(Project* project) override;
  void Redraw() const override;
protected:
  void OnProjectChanged(wxCommandEvent& event);
private:
  DataGridDisplay* data_grid_display_ = nullptr;

};

}  // namespace plot


