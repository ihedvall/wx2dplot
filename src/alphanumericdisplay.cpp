/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

// ReSharper disable CppMemberFunctionMayBeConst
#include "plot/alphanumericdisplay.h"

#include <set>
#include <sstream>

#include <wx/menu.h>

#include "plot/project.h"

namespace plot {

wxBEGIN_EVENT_TABLE(AlphaNumericDisplay, wxListView)
wxEND_EVENT_TABLE()

AlphaNumericDisplay::AlphaNumericDisplay(wxWindow *parent, wxWindowID id)
  : wxListView(parent, id, wxDefaultPosition, wxDefaultSize,
    wxLC_REPORT | wxLC_SINGLE_SEL | wxLC_VIRTUAL) {
  wxListCtrl::EnableCheckBoxes(true);
  wxListCtrl::SetMinSize({100, -1});
  InsertColumn(0, "Use", wxLIST_FORMAT_LEFT, 50);
  InsertColumn(1, "Name",wxLIST_FORMAT_LEFT, 200);
  InsertColumn(2, "Value",wxLIST_FORMAT_RIGHT, 100);
  InsertColumn(3, "Unit",wxLIST_FORMAT_LEFT, 75);
  InsertColumn(4, "Range",wxLIST_FORMAT_LEFT, 150);
  InsertColumn(5, "Master",wxLIST_FORMAT_LEFT, 100);
  InsertColumn(6, "Description",wxLIST_FORMAT_LEFT, 300);

  Bind(wxEVT_LIST_ITEM_CHECKED, &AlphaNumericDisplay::OnItemChecked,
    this);
  Bind(wxEVT_LIST_ITEM_UNCHECKED, &AlphaNumericDisplay::OnItemUnchecked,
    this);
  Bind(wxEVT_LIST_ITEM_ACTIVATED, &AlphaNumericDisplay::OnItemChecked,
    this);
  Bind(wxEVT_LIST_ITEM_RIGHT_CLICK, &AlphaNumericDisplay::OnItemRightClick,
    this);
  Bind(wxEVT_MENU, &AlphaNumericDisplay::OnRemoveSignal,
    this, wxID_DELETE);
  Bind(wxEVT_MENU, &AlphaNumericDisplay::OnRemoveAllSignals,
    this, wxID_CLEAR);
  Bind(wxEVT_MENU, &AlphaNumericDisplay::OnClearAllSignals,
    this, wxID_REPLACE_ALL);
}

void AlphaNumericDisplay::SetProject(Project *project) {
  const auto* old_project = project_;
  project_ = project;
  if (project_ != nullptr && old_project != project_) {
    project_->Bind(PROJECT_CHANGED, &AlphaNumericDisplay::OnProjectChanged,
      this);
    project_->Bind(MASTER_CHANGED, &AlphaNumericDisplay::OnMasterChanged,
      this);
    project_->Bind(PLOT_MASTER_CHANGED, &AlphaNumericDisplay::OnMasterChanged,
      this);
  }
  if (project_ == nullptr) {
    Redraw();
  }
}

void AlphaNumericDisplay::Redraw() {
  // Save the selected items so they still is selected after redraw
  // This is a name, source pair
  std::set<std::string> selected_list;
  for (long selected = GetFirstSelected(); selected >= 0;
            selected = GetNextSelected(selected)) {
    const std::string name = GetItemText(selected, 1).utf8_string();
    if (!name.empty()) {
      selected_list.emplace(name);
    }
  }
  DeleteAllItems();

  if (project_ == nullptr) {
    return;
  }

  const auto& signal_list = project_->GetSignals();
  const size_t item_count = signal_list.size();
  SetItemCount(static_cast<long>(item_count));

  for ( const std::string& name : selected_list) {
    if (const long find = project_->GetSignalByName(name,""); find >= 0) {
      Select(find);
      EnsureVisible(find);
    }
  }

  if (item_count > 0) {
    RefreshItems(0, static_cast<long>(item_count) - 1);
  } else {
    Refresh();
  }

}
bool AlphaNumericDisplay::OnGetItemIsChecked(long item) const {
  if (project_ == nullptr || item < 0) {
    return false;
  }
  const Signal* signal = project_->GetSignalByRow(item);
  if (signal == nullptr) {
    return false;
  }
  return signal->IsActive();
}

wxString AlphaNumericDisplay::OnGetItemText(long item, long column) const {
  wxString text;
  if (project_ == nullptr || item < 0) {
    return text;
  }
  const Signal* signal = project_->GetSignalByRow(item);
  if (signal == nullptr) {
    return text;
  }
  const int precision = signal->GetPrecision();
  const std::string& name = signal->GetName();
  const std::string& unit = signal->GetUnit();
  const std::string& master = signal->GetMasterName();
  switch (column) {
  case 0:
    break;

  case 1: // Name
    text = wxString::FromUTF8(name);
    break;

  case 2: {
    // Value
    const double x_value = project_->GetMasterReference();
    const SignalValue value = signal->SignalValues().GetValueByMaster(x_value);
    if (!value.IsValid()) {
      text = "*";
      break;
    }

    if (const auto& enum_list = signal->GetEnumList();
        !enum_list.empty()) {
      const std::string enum_value = signal->GetEnum(
        static_cast<int>(value.GetValue<int>()));
      text = wxString::FromUTF8(enum_value);
    } else {
      text = wxString::FromDouble(value.GetValue<double>(), precision);
    }
    break;
  }

  case 3:  // Unit
    text = wxString::FromUTF8(unit);
    break;

  case 4: // Range Min..Max Unit
    if (signal->GetMax() > signal->GetMin()) {
      std::wostringstream range;
      range << wxString::FromDouble(signal->GetMin(), precision)
        << L".." << wxString::FromDouble(signal->GetMax(), precision);
      if (!unit.empty()) {
        range << L" " << wxString::FromUTF8(unit);
      }
      text = range.str();
    }
    break;

  case 5: // MasterName
    if (signal->IsMaster() ) {
      text = wxString::FromUTF8(master);
    }
    break;

  case 6:  // Description
    text = wxString::FromUTF8(signal->GetDescription());
    break;

  default:
    break;
  }
  return text;
}

// ReSharper disable once CppMemberFunctionMayBeConst
// ReSharper disable once CppParameterMayBeConstPtrOrRef
void AlphaNumericDisplay::OnItemChecked(wxListEvent& event) {
  if (project_ == nullptr) {
    return;
  }
  const long item = event.GetIndex();
  if (Signal* signal = project_->GetSignalByRow(item); signal != nullptr) {
    signal->SetActive(true);
  }
  wxCommandEvent changed(PROJECT_CHANGED);
  project_->ProcessEventLocally(changed);

}

// ReSharper disable once CppMemberFunctionMayBeConst
// ReSharper disable once CppParameterMayBeConstPtrOrRef
void AlphaNumericDisplay::OnItemUnchecked(wxListEvent& event) {
  if (project_ == nullptr) {
    return;
  }
  const long item = event.GetIndex();
  if (Signal* signal = project_->GetSignalByRow(item); signal != nullptr) {
    signal->SetActive(false);
  }
  wxCommandEvent event1(PROJECT_CHANGED);
  project_->ProcessEventLocally(event1);
}

void AlphaNumericDisplay::OnProjectChanged(wxCommandEvent& event) {
  Redraw();
  event.Skip();
}

// ReSharper disable once CppMemberFunctionMayBeConst
void AlphaNumericDisplay::OnMasterChanged(wxCommandEvent& event) {
  event.Skip();
  if (project_ == nullptr) {
    return;
  }
  // Update all value deoendent on the X-value.
  // Set default value to false.
  RefreshItems(0,
    static_cast<long>(GetItemCount() - 1));

}

void AlphaNumericDisplay::OnItemRightClick(wxListEvent& event) {
  if (project_ == nullptr) {
    return;
  }
  const long item = event.GetIndex();
  const Signal* signal = project_->GetSignalByRow(item);
  if (signal == nullptr) {
    return;
  }
  Select(item, true);

  std::ostringstream menu_text;
  menu_text << "Remove Signal: " << signal->GetName();

  wxMenu menu;
  menu.Append(wxID_REPLACE_ALL, L"Remove All Signals from Plot");
  menu.AppendSeparator();
  if (!project_->IsMaster(*signal)) {
    menu.Append(wxID_DELETE, wxString::FromUTF8(menu_text.str()));
  }
  menu.Append(wxID_CLEAR, L"Remove All Signals");
  PopupMenu(&menu, event.GetPoint());

  wxCommandEvent project_changed(PROJECT_CHANGED);
  project_->ProcessEventLocally(project_changed);

}

void AlphaNumericDisplay::OnRemoveSignal(wxCommandEvent&) {
  if (project_ == nullptr) {
    return;
  }

  const long item = GetFirstSelected();
  Signal* signal = project_->GetSignalByRow(item);
  if (signal == nullptr) {
    return;
  }

  project_->DeleteSignal(signal->GetName(), signal->GetSource());
  wxCommandEvent project_changed(PROJECT_CHANGED);
  project_->ProcessEventLocally(project_changed);
}

void AlphaNumericDisplay::OnRemoveAllSignals(wxCommandEvent& ) {
  if (project_ == nullptr) {
    return;
  }
  project_->ClearSignals();

  wxCommandEvent project_changed(PROJECT_CHANGED);
  project_->ProcessEventLocally(project_changed);
}

void AlphaNumericDisplay::OnClearAllSignals(wxCommandEvent& event) {
  if (project_ == nullptr) {
    return;
  }
  for (auto& signal : project_->GetSignals()) {
    signal.SetActive(false);
  }

  wxCommandEvent project_changed(PROJECT_CHANGED);
  project_->ProcessEventLocally(project_changed);
}

} // plot