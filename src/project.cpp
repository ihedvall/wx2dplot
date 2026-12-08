/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/project.h"

#include <algorithm>

wxDEFINE_EVENT(PROJECT_CHANGED, wxCommandEvent);
wxDEFINE_EVENT(MASTER_CHANGED, wxCommandEvent);
wxDEFINE_EVENT(PLOT_MASTER_CHANGED, wxCommandEvent);

namespace {

struct
{
  bool operator()(const plot::Signal& a, const plot::Signal& b) const {
    return a < b;
  }
} SignalLess;

}

namespace plot {

Project::Project(const Project& project)
  : wxEvtHandler(),
    signals_(project.signals_),
    name_(project.name_),
    description_(project.description_),
    utc_base_time_(project.utc_base_time_),
    master_value_(0.0),
    include_zero_x_(project.include_zero_x_),
    include_zero_y_(project.include_zero_y_) {
}


Project::Project(Project&& project)
 noexcept   : wxEvtHandler(),
    signals_(std::move(project.signals_)),
    name_(std::move(project.name_)),
    description_(std::move(project.description_)),
    utc_base_time_(project.utc_base_time_),
    master_value_(0.0),
    include_zero_x_(project.include_zero_x_),
    include_zero_y_(project.include_zero_y_) {
}

Project& Project::operator = (const Project& project) {
  if (this == &project) {
    return *this;
  }
  name_ = project.name_;
  description_ = project.description_;
  signals_ = project.signals_;
  utc_base_time_ = project.utc_base_time_;
  master_value_ = 0.0,
  include_zero_x_ = project.include_zero_x_;
  include_zero_y_ = project.include_zero_y_;
  return *this;
}

bool Project::IsMaster(const Signal& signal) const {
  const std::string& name = signal.GetName();
  const std::string& source = signal.GetSource();
  return std::ranges::any_of(signals_,
    [&] (const Signal& signal1) ->bool {
    return signal1.GetMasterName() == name &&
           signal1.GetMasterSource() == source;
    });
}

void Project::AddSignal(const Signal& signal) {
  signals_.emplace_back(signal);
}

long Project::GetSignalByName(const std::string& name) const {
  for (size_t index = 0; index < signals_.size(); ++index) {
    const Signal& signal = signals_[index];
    if (signal.GetName() == name) {
      return static_cast<long>(index);
    }
  }
  return -1;
}

long Project::GetSignalByName(const std::string &name,
                              const std::string& source) const {
  for (size_t index = 0; index < signals_.size(); ++index) {
    const Signal& signal = signals_[index];
    if (source.empty() && signal.GetName() == name) {
      return static_cast<long>(index);
    }
    if (signal.GetName() == name && signal.GetSource() == source) {
      return static_cast<long>(index);
    }
  }
  return -1;
}

Signal* Project::GetSignalByRow(long index) {
  if (index < 0 || index >= static_cast<long>(signals_.size())) {
    return nullptr;
  }
  return &signals_[index];
}

const Signal* Project::GetSignalByRow(long index) const {
  if (index < 0 || index >= static_cast<long>(signals_.size())) {
    return nullptr;
  }
  return &signals_[index];
}

void Project::SortSignals() {
  std::ranges::sort(signals_, SignalLess);
}

void Project::DeleteSignal(std::string name, std::string source) {
  // Note that the name and source string shall not be references.
  // If references, the actual string may be deleted and cause a crash.
  std::erase_if(signals_, [&](const auto& signal) -> bool {
    return signal.GetName() == name && signal.GetSource() == source;
  });
}

void Project::SetMasterReference(double value) {
  master_value_ = value;
}

double Project::GetMasterReference() const {
  return master_value_;
}

std::string Project::GetMasterName() const {
  for (const Signal& signal : signals_) {
    const std::string& master_name = signal.GetMasterName();
    const std::string& master_source = signal.GetMasterSource();
    if (const Signal* master = GetMaster(master_name, master_source);
        master != nullptr ) {
      return master->GetName();
    }
  }
  return {};
}

std::string Project::GetMasterUnit() const {
  for (const Signal& signal : signals_) {
    const std::string& master_name = signal.GetMasterName();
    const std::string& master_source = signal.GetMasterSource();
    if (const Signal* master = GetMaster(master_name, master_source);
        master != nullptr ) {
      return master->GetUnit();
    }
  }
  return {};
}

int Project::GetMasterPrecision() const {
  for (const Signal& signal : signals_) {
    const std::string& master_name = signal.GetMasterName();
    const std::string& master_source = signal.GetMasterSource();
    if (const Signal* master = GetMaster(master_name, master_source);
        master != nullptr ) {
      return master->GetPrecision();
        }
  }
  return -1;
}

Signal* Project::GetMaster(const std::string& name, const std::string& source) {
  auto itr = std::ranges::find_if(signals_, [&](const auto& signal) -> bool {
    return signal.GetName() == name && signal.GetSource() == source;
  });
  return itr != signals_.end() ?&(*itr) : nullptr;
}

const Signal* Project::GetMaster(const std::string& name,
                                 const std::string& source) const {
  const auto itr = std::ranges::find_if(signals_, [&](const auto& signal) -> bool {
    return signal.GetName() == name && signal.GetSource() == source;
  });
  return itr != signals_.cend() ? &(*itr) : nullptr;
}

} // plot