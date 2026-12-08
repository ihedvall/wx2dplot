/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <wx/imaglist.h>
#include <wx/listctrl.h>
#include <wx/splitter.h>

#include "plot/layerwindow.h"
#include "plot/alphanumericdisplay.h"
#include "plot/lineplotdisplay.h"
#include "plot/masterdisplay.h"
#include "plot/legenddisplay.h"
#include "plot/projectdisplay.h"
#include "plot/project.h"

namespace plot {

class LinePlotWindow : public LayerWindow {
public:
  LinePlotWindow() = delete;
  explicit LinePlotWindow(wxWindow *parent, wxWindowID id = wxID_ANY);

  void SetProject(Project* project) override;
  void Redraw() const override;

protected:
  void OnProjectChanged(wxCommandEvent& event);
private:
  AlphaNumericDisplay* alphanumeric_display_ = nullptr;
  LinePlotDisplay* lineplot_display_ = nullptr;
  LegendDisplay* legend_display_ = nullptr;
  MasterDisplay* master_display_ = nullptr;
  wxSplitterWindow* main_splitter_ = nullptr;

};

}
