/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <string>
#include <vector>
#include <cstdint>
// ReSharper disable once CppUnusedIncludeDirective
#include <ranges>
#include <algorithm>


#include "plot/signal.h"
#include "wx/event.h"

wxDECLARE_EVENT(PROJECT_CHANGED, wxCommandEvent);
wxDECLARE_EVENT(MASTER_CHANGED, wxCommandEvent);
wxDECLARE_EVENT(PLOT_MASTER_CHANGED, wxCommandEvent);
namespace plot {

class Project : public wxEvtHandler {
public:
  Project() = default;
 ~Project() override = default;
  Project(const Project& project);
  Project(Project&& project) noexcept;

  Project& operator=(const Project& project);

  [[nodiscard]] bool IsEmpty() const { return signals_.empty(); }
  [[nodiscard]] bool IsMaster(const Signal& signal) const;

  void SetName(std::string name) { name_ = std::move(name); }
  [[nodiscard]] const std::string& GetName() const { return name_; }

  void SetDescription(std::string description) {
    description_ = std::move(description);
  }
  [[nodiscard]] const std::string& GetDescription() const {
    return description_;
  }

  void SetUtcBaseTime(uint64_t utc_base_time) { utc_base_time_ = utc_base_time; }
  [[nodiscard]] uint64_t GetUtcBaseTime() const { return utc_base_time_; }

  void SetIncludeZeroX(bool include_zero_x) { include_zero_x_ = include_zero_x; }
  [[nodiscard]] bool GetIncludeZeroX() const { return include_zero_x_; }

  void SetIncludeZeroY(bool include_zero_y) { include_zero_y_ = include_zero_y; }
  [[nodiscard]] bool GetIncludeZeroY() const { return include_zero_y_; }

  [[nodiscard]] const std::vector<Signal>& GetSignals() const {
    return signals_;
  }
  [[nodiscard]] std::vector<Signal>& GetSignals() {
    return signals_;
  }
  void AddSignal(const Signal& signal);

  [[nodiscard]] long GetSignalByName(const std::string& name) const;
  [[nodiscard]] long GetSignalByName(const std::string& name,
                                     const std::string& source) const;

  template<typename T>
  [[nodiscard]] Signal* GetSignalByUserObject(const T* user_object);

  template<typename T>
  [[nodiscard]] const Signal* GetSignalByUserObject(const T* user_object) const;
  [[nodiscard]] Signal* GetSignalByRow(long row);
  [[nodiscard]] const Signal* GetSignalByRow(long row) const;

  void SortSignals();
  void DeleteSignal(std::string name, std::string source);
  void ClearSignals() { signals_.clear(); }

  void SetMasterReference(double value);
  [[nodiscard]] double GetMasterReference() const;

  [[nodiscard]] std::string GetMasterName() const;
  [[nodiscard]] std::string GetMasterUnit() const;
  [[nodiscard]] int GetMasterPrecision() const;
  [[nodiscard]] Signal* GetMaster(const std::string& name,
                                  const std::string& source);
  [[nodiscard]]const Signal* GetMaster(const std::string& name,
                                       const std::string& source) const;
protected:
  std::vector<Signal> signals_;
private:
  std::string name_;
  std::string description_;

  uint64_t utc_base_time_ = 0;
  double master_value_ = 0.0;
  bool include_zero_x_ = true;
  bool include_zero_y_ = false;
};

template< typename T>
Signal* Project::GetSignalByUserObject(const T* user_object) {

  auto itr = std::ranges::find_if(
    signals_, [&](const Signal& signal) -> bool {
    return signal.GetUserObject<T>() == user_object;
  });

  if (itr == signals_.end()) {
    return nullptr;
  }
  return &(*itr);
}

template <typename T>
const Signal* Project::GetSignalByUserObject(const T* user_object) const {
  const auto itr = std::ranges::find_if(
    signals_, [&](const auto& signal) -> bool {
    return signal.GetUserObject() == user_object;
  });
  if (itr == signals_.cend()) {
    return nullptr;
  }
  return &(*itr);
}

} // namespace plot


