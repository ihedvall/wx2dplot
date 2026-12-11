/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

// ReSharper disable CppParameterMayBeConstPtrOrRef
#include "plot/datagriddisplay.h"

namespace plot {
DataGridDisplay::DataGridDisplay(wxWindow* parent, wxWindowID id)
  : wxGrid(parent, id) {
  table_ = new DataGridTable;
  SetTable(table_, true);
  wxGrid::SetMinSize({-1, 200});
  UseNativeColHeader(true);
  // HideRowLabels();
  EnableGridLines(true);

  // There is a bug in wxGrid grid lines. The solution is to
  // hide that label column.
  SetRowLabelSize(0);

  EnableEditing(false);
  //SetCellHighlightPenWidth(0);
  //SetCellHighlightROPenWidth(0);
  //SetGridLineColour(GetDefaultCellBackgroundColour());
  SetDefaultCellBackgroundColour(GetLabelBackgroundColour());
  SetLabelBackgroundColour(GetDefaultCellBackgroundColour());
  SetLabelTextColour(GetDefaultCellTextColour());

  SetSelectionBackground(GetDefaultCellBackgroundColour());
  SetSelectionForeground(GetDefaultCellTextColour());
  SetSelectionMode(wxGridSelectRowsOrColumns);

  Bind(wxEVT_GRID_LABEL_LEFT_DCLICK, &DataGridDisplay::OnLabelDoubleClick, this);
}

DataGridDisplay::~DataGridDisplay() {
  project_ = nullptr;
  table_ = nullptr;
}

void DataGridDisplay::SetProject(Project* project) {
  project_ = project;
  if (table_ != nullptr) {
    table_->SetProject(project);
  }
  Redraw();
  ForceRefresh();
}

void DataGridDisplay::Redraw() {
  if (table_ == nullptr) {
    return;
  }
  table_->CreateSignalList();
  BeginBatch();
  ClearGrid();

  const int new_cols = table_->GetNumberCols();
  UpdateNofCols(current_cols_, new_cols);
  current_cols_ = new_cols;

  const int new_rows = table_->GetNumberRows();
  UpdateNofRows(current_rows_, new_rows);
  current_rows_ = new_rows;

  AutoSizeColumns();
  EndBatch();

  ForceRefresh();
}

void DataGridDisplay::UpdateNofCols(int old_cols, int new_cols) {
  if (new_cols > old_cols) {
    wxGridTableMessage msg(table_,wxGRIDTABLE_NOTIFY_COLS_APPENDED,
      new_cols - old_cols );
    ProcessTableMessage(msg);
  } else if (new_cols < old_cols) {
    wxGridTableMessage msg(table_,wxGRIDTABLE_NOTIFY_COLS_DELETED,
      new_cols, old_cols - new_cols );
    ProcessTableMessage(msg);
  }
}

void DataGridDisplay::UpdateNofRows(int old_rows, int new_rows) {
  if (new_rows > old_rows) {
    wxGridTableMessage msg(table_,wxGRIDTABLE_NOTIFY_ROWS_APPENDED,
      new_rows - old_rows );
    ProcessTableMessage(msg);
  } else if (new_rows < old_rows) {
    wxGridTableMessage msg(table_,wxGRIDTABLE_NOTIFY_ROWS_DELETED,
      new_rows, old_rows - new_rows );
    ProcessTableMessage(msg);
  }
}

void DataGridDisplay::OnLabelDoubleClick(wxGridEvent& event) {
  if (project_ == nullptr || table_ == nullptr) {
    return;
  }
  int column = event.GetCol();
  if (column == 0) {
    return;
  }
  --column;
  const auto index = static_cast<size_t>(column);
  const GridSignalList& sorted_list = table_->GetSignalList();
  if (index >= sorted_list.size()) {
    return;
  }
  const Signal* signal = sorted_list[index];
  if (signal == nullptr) {
    return;
  }
  const std::string signal_name = signal->GetName();
  const std::string signal_source = signal->GetSource();
  project_->DeleteSignal(signal_name, signal_source);
  SetProject(project_);
  Redraw();
}
} // plot