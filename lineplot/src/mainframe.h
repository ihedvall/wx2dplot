/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <wx/wx.h>
#include <wx/docview.h>
#include <wx/timer.h>
#include <wx/splitter.h>

#include "configwindow.h"
#include "plot/lineplotwindow.h"
#include "plot/alphanumericwindow.h"
#include "plot/datagridwindow.h"
namespace plot {

class LinePlotDocument;
class LinePlotWindow;

class MainFrame : public wxDocParentFrame {
 public:
  MainFrame(wxDocManager* doc_manager,
            const wxString& title,
            const wxPoint& start_pos,
            const wxSize& start_size,
            bool maximized);

  [[nodiscard]] LayerWindow* GetFrame() const;
  [[nodiscard]] static LinePlotDocument* GetDoc();
  void Redraw();
  void SetTitle(const wxString& title) override;
 private:
  ConfigWindow* config_window_ = nullptr;
  LinePlotWindow* lineplot_frame_ = nullptr;
  AlphaNumericWindow* alphanumeric_frame_ = nullptr;
  DataGridWindow* data_grid_frame_ = nullptr;
  wxSplitterWindow* splitter_ = nullptr;

  wxMenuBar* menu_bar_ = nullptr;
  wxStatusBar* status_bar_ = nullptr;
  wxTimer* timer_ = nullptr;

  void OnClose(wxCloseEvent& event);
  void OnAbout(wxCommandEvent& event);
  void OnAppearance(wxCommandEvent& event);
  void OnGraphColor(wxCommandEvent& event);
  void OnDropFiles(wxDropFilesEvent& event);
  void OnSinusPlot(wxCommandEvent& event);
  void OnSinusAlpha(wxCommandEvent& event);
  void OnDataGrid(wxCommandEvent& event);

  void OnUpdateEmptyProject(wxUpdateUIEvent& event);
  void OnUpdateNoDocument(wxUpdateUIEvent& event);
  void OnTimer(wxTimerEvent& event);

  wxDECLARE_EVENT_TABLE();
};

} // end namespace bus

