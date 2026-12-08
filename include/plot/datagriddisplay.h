/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <wx/grid.h>

#include "plot/project.h"

#include "plot/datagridtable.h"

namespace plot {

class DataGridDisplay : public wxGrid {
public:
  DataGridDisplay() = delete;
  explicit DataGridDisplay(wxWindow* parent, wxWindowID id = wxID_ANY);
  ~DataGridDisplay() override;

  void SetProject(Project* project);
  [[nodiscard]] Project* GetProject() const { return project_; }

  void Redraw();

private:
  Project* project_ = nullptr;
  DataGridTable* table_ = nullptr;
  int current_cols_ = 0;
  int current_rows_ = 0;
  void UpdateNofCols(int old_cols, int new_cols );
  void UpdateNofRows(int old_rows, int new_rows );
  void OnLabelDoubleClick(wxGridEvent& event);
};

}  // namespace plot

