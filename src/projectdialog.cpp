/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/projectdialog.h"

#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/stockitem.h>
#include <wx/textctrl.h>
#include <wx/valtext.h>

namespace plot {
ProjectDialog::ProjectDialog(wxWindow* parent,
                             Project& project,
                             std::set<std::string> invalid_names)
: wxDialog( parent, wxID_ANY, L"Change Name and Description",
  wxDefaultPosition, wxDefaultSize,
   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxMAXIMIZE_BOX),
  invalid_names_(std::move(invalid_names)),
  project_(project),
  name_(wxString::FromUTF8(project.GetName())),
  description_(wxString::FromUTF8(project.GetDescription()))
{

  auto* name_ctrl = new wxTextCtrl(this, wxID_ANY, name_,
    wxDefaultPosition,wxDefaultSize, 0,  wxTextValidator(
      wxFILTER_ASCII | wxFILTER_EMPTY, &name_));
  name_ctrl->SetMinSize({20*10,-1});

  auto* desc_ctrl = new wxTextCtrl(this, wxID_ANY, description_,
    wxDefaultPosition,wxDefaultSize, 0,
        wxTextValidator(wxFILTER_NONE, &description_));
  desc_ctrl->SetMinSize({20*10,-1});
  ok_button_ = new wxButton(this, wxID_OK,
                                  wxGetStockLabel(wxID_OK));
  auto* cancel_button = new wxButton(this, wxID_CANCEL,
                                       wxGetStockLabel(wxID_CANCEL));
  auto* name_label = new wxStaticText(this, wxID_ANY,
    L"Name:");
  auto* desc_label = new wxStaticText(this, wxID_ANY,
    L"Description:");

  int label_width = 100;
  label_width = std::max(label_width,name_label->GetBestSize().GetX());
  label_width = std::max(label_width,desc_label->GetBestSize().GetX());

  name_label->SetMinSize({label_width, -1});
  desc_label->SetMinSize({label_width, -1});

  auto* name_sizer = new wxBoxSizer(wxHORIZONTAL);
  name_sizer->Add(name_label, 0,
                 wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
  name_sizer->Add(name_ctrl, 0,
    wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, 5);

  auto* desc_sizer = new wxBoxSizer(wxHORIZONTAL);
  desc_sizer->Add(desc_label, 0,
    wxALIGN_CENTER_VERTICAL | wxLEFT, 5);
  desc_sizer->Add(desc_ctrl, 0,
    wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, 5);

  auto* system_sizer = new wxStdDialogButtonSizer();
  system_sizer->AddButton(ok_button_);
  system_sizer->AddButton(cancel_button);
  system_sizer->Realize();

  auto* main_sizer = new wxBoxSizer(wxVERTICAL);
  main_sizer->Add(name_sizer, 0,
    wxALIGN_LEFT| wxALL | wxEXPAND, 5);
  main_sizer->Add(desc_sizer, 0,
    wxALIGN_LEFT | wxALL | wxEXPAND, 5);
  main_sizer->Add(system_sizer, 0, wxALIGN_CENTER_HORIZONTAL | wxBOTTOM | wxLEFT | wxRIGHT, 10);

  SetSizerAndFit(main_sizer);
  ok_button_->SetDefault();
}

bool ProjectDialog::Validate() {
  TransferDataFromWindow();
  if (!wxDialog::Validate()) {
    return false;
  }
  name_.Trim(true).Trim(false);
  description_.Trim(true).Trim(false);
  const std::string name = name_.utf8_string();
  const std::string desc = description_.utf8_string();
  if (const bool exist = invalid_names_.find(name) != invalid_names_.cend();
      exist) {
    wxMessageBox("Invalid project name.\nMaybe duplicate.", "Error",
      wxOK | wxICON_ERROR);
    return false;
  };

  project_.SetName(name);
  project_.SetDescription(desc);
  return true;
}



} // plot