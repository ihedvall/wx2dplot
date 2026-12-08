/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <string>
#include <map>
#include <algorithm>
#include <optional>
#include <any>
#include <stdexcept>

#include <wx/xml/xml.h>

#include <plot/signalvalue.h>
#include <plot/signalvaluelist.h>

namespace plot {

using PlotEnumList = std::map<int64_t, std::string>;

class Signal {
public:
  Signal() = default;
  virtual ~Signal() = default;

  Signal(const Signal& signal) = default;
  Signal& operator = (const Signal& signal) = default;

  bool operator < (const Signal& signal) const {
    if (name_ < signal.name_) return true;
    if (name_ > signal.name_) return false;
    return source_ < signal.source_;
  }

  void SetSelected(bool selected) { selected_ = selected; }
  [[nodiscard]] bool IsSelected() const { return selected_; }

  void SetActive(bool active) { active_ = active; }
  [[nodiscard]] bool IsActive() const { return active_; }

  void SetType(SignalValueType type);
  [[nodiscard]] SignalValueType GetType() const { return type_; }

  void SetName(std::string name) { name_ = std::move(name); }
  [[nodiscard]] const std::string& GetName() const { return name_; }

  void SetDescription(std::string description) {
    description_ = std::move(description);
  }
  [[nodiscard]] const std::string& GetDescription() const { return description_; }

  void SetUnit(std::string unit) { unit_ = std::move(unit); }
  [[nodiscard]] const std::string& GetUnit() const { return unit_; }

  void SetSource(std::string source) { source_ = std::move(source); }
  [[nodiscard]] const std::string& GetSource() const { return source_; }

  void SetMin(double min) { min_ = min; }
  [[nodiscard]] double GetMin() const;

  void SetMax(double max) { max_ = max; }
  [[nodiscard]] double GetMax() const;

  void SetHighWarning(double warning) {
    warning_ = warning;
  }
  [[nodiscard]] const std::optional<double>& GetHighWarning() const {
    return warning_;
  }
  void SetEnumList(PlotEnumList enum_list) {
    enum_list_ = std::move(enum_list);
  }
  [[nodiscard]] const PlotEnumList& GetEnumList() const {
    return enum_list_;
  }
  [[nodiscard]] std::string GetEnum(int value) const;

  void SetMaster(bool master) { master_ = master; }
  [[nodiscard]] bool IsMaster() const { return master_; }

  void SetPrecision(int precision) { precision_ = precision; }
  [[nodiscard]] int GetPrecision() const { return precision_; }


  void SetMasterName(std::string master_name) const {
    master_name_ = std::move(master_name);
  }
  [[nodiscard]] const std::string& GetMasterName() const {
    return master_name_;
  }

  void SetMasterSource(std::string master_source) const {
    master_source_ = std::move(master_source);
  }
  [[nodiscard]] const std::string& GetMasterSource() const {
    return master_source_;
  }

  template <typename T>
  void SetUserObject(T* user_object) { user_object_ = user_object; }

  template <typename T>
  [[nodiscard]] T* GetUserObject() const;

  [[nodiscard]] bool IsLatestUpdated() const;
  void SetLatestValue(const SignalValue& value);
  [[nodiscard]] SignalValue GetLatestValue() const;

  SignalValueList& SignalValues();
  const SignalValueList& SignalValues() const;

  void ReadXml(const wxXmlNode& root);
  void SaveXml(wxXmlNode* root) const;

 private:
  bool selected_ = false; ///< Selected means that it can be used in the display
  bool active_ = true; ///< Show means that it shall be displayed

  SignalValueType type_ = SignalValueType::kUndefined;

  std::string name_; ///< This will be used as a signal label.
  std::string description_;
  std::string unit_;
  std::string source_; ///< Source or device description
  PlotEnumList enum_list_;

  bool master_ = false;
  mutable std::string master_name_;  ///< Look-up name of master signal
  mutable std::string master_source_; ///< Look-up source of master signal

  double min_ = 0.0; ///< Normally the min range on Y-axis
  double max_ = 0.0;
  std::optional<double> warning_ = 0.0; ///< (High) warning limit
  int precision_ = -1; ///< Number of decimals to show
  std::any user_object_;
  SignalValueList value_list_;

};

template <typename T>
T* Signal::GetUserObject() const {
  if (!user_object_.has_value()) {
    return nullptr;
  }
  try {
     return std::any_cast<T*>(user_object_);
  } catch (std::exception&) {
    // The any_cast failed. An error log might be OK here.
  }
  return nullptr;
}

} // namespace plot

