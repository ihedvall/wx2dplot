/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <string_view>
#include <vector>

#include <wx/xml/xml.h>

#include "plot/project.h"
#include "plot/layerwindow.h"

namespace plot {

enum class LayoutType {
  kLinePlotLayout = 0,
  kAlphaNumericLayout,
  kDataGridLayout,
  kCustomLayout,
};

class Layer : public Project {
public:
  Layer();;
  Layer(Project&& project, LayoutType layout_type);

  bool operator==(const Layer& layer) const;

  [[nodiscard]] size_t GetIndex() const { return index_; }

  void SetLayerWindow(LayerWindow* layer_window) {
    layer_window_ = layer_window;
  }
  [[nodiscard]] const LayerWindow* GetLayerWindow() const {
    return layer_window_;
  }

  void SetLayoutType(LayoutType type) { layout_type_ = type; }
  [[nodiscard]] LayoutType GetLayoutType() const { return layout_type_; }
  void SetLayoutTypeAsString(const std::string& type);
  [[nodiscard]] const std::string_view& GetLayoutTypeAsString() const;

  void ReadXml(const wxXmlNode& root);
  void SaveXml(wxXmlNode* root) const;
protected:
    void SetIndex(size_t index) { index_ = index; }
private:
  LayoutType layout_type_ = LayoutType::kCustomLayout;
  size_t index_ = 0; ///< Unique index that is used internally
  LayerWindow* layer_window_ = nullptr;

  void ReadSignals(const wxXmlNode& root);
};

}  // namespace plot


