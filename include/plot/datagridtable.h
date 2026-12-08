/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <deque>

#include <wx/grid.h>

#include "plot/project.h"

namespace plot {
using GridSignalList = std::deque<const Signal*>;

class DataGridTable : public wxGridTableBase {
public:
  void SetProject(Project* project);
  [[nodiscard]] Project* GetProject() const { return project_; }
  [[nodiscard]] const GridSignalList& GetSignalList() const {
    return sorted_list_;
  }
  int GetNumberRows() override;
  int GetNumberCols() override;

  wxString GetValue(int row, int col) override;
  void SetValue(int row, int col, const wxString& value) override;

  [[nodiscard]] wxString GetCornerLabelValue() const override;
  wxString GetRowLabelValue(int row) override;
  wxString GetColLabelValue(int col) override;
private:
  Project* project_ = nullptr;
  std::deque<const Signal*> sorted_list_;


  void CreateSignalList();

};

}  // namespace plot


