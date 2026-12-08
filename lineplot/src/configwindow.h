/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <wx/panel.h>
#include <wx/treectrl.h>
#include <wx/bmpbndl.h>
#include <wx/vector.h>

namespace plot {

enum class ConfigType : int {
  kConfig = 0,
  kDataFiles,
  kDataFile,
  kDbFile,
  kHexFile,
  kAnyFile,
  kLayers,
  kLayer,
};

class LinePlotDocument;

class ConfigData final : public wxTreeItemData {
public:
  ConfigData() = delete;
  explicit ConfigData(ConfigType type)
      : type_(type) {}
  explicit ConfigData(ConfigType type, wxString name )
      : name_(std::move(name)), type_(type) {}

  explicit ConfigData(ConfigType type, size_t index)
      : index_(index), type_(type) {}

  bool operator==(const ConfigData& rhs) const {
    return name_ == rhs.name_ && type_ == rhs.type_;
  }

  [[nodiscard]] const wxString& GetName() const { return name_; }
  [[nodiscard]] ConfigType GetType() const { return type_; }
  [[nodiscard]] size_t GetIndex() const { return index_; }
private:
  wxString name_;
  ConfigType type_ = ConfigType::kConfig;
  size_t index_ = 0;
};

class ConfigWindow : public wxPanel {
public:
  explicit ConfigWindow(wxWindow* parent, wxWindowID id = wxID_ANY);

 [[nodiscard]] static LinePlotDocument* GetDoc() ;


  void Redraw() const;
private:
  wxTreeCtrl* tree_ctrl_ = nullptr;
  wxVector<wxBitmapBundle> image_list_;
  void CreateImageList();
  void RedrawLayers(const wxTreeItemId& root) const;
  void RedrawDataFiles(const wxTreeItemId& root) const;
  void OnItemRightClick(wxTreeEvent& event);
  void OnEditLayer(wxCommandEvent& event);
  wxDECLARE_EVENT_TABLE();
};

}  // namespace plot


