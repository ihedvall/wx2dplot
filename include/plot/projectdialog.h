/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <set>

#include <wx/button.h>
#include <wx/dialog.h>

#include "plot/project.h"

namespace plot {

class ProjectDialog : public wxDialog {
public:
  explicit ProjectDialog(wxWindow* parent, Project& project,
                         std::set<std::string> invalid_names);

 bool Validate() override;

private:
 std::set<std::string> invalid_names_;
  Project& project_;
  wxString name_;
  wxString description_;
  wxButton* ok_button_ = nullptr;

};

}  // namespace plot


