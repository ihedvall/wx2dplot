/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/xaxis.h"

#include "plot/project.h"

namespace plot {

XAxis::XAxis(const Project& project) {
  Init(project);
}

void XAxis::Init(const Project& project) {
  const auto& signals = project.GetSignals();
  bool first = true;
  std::string x_unit;

  for (const auto& signal : signals) {
    if (!signal.IsActive()) {
      continue;
    }
    // It is possible to check if it is enabled.
    // If the signal is disabled then it is not included in the plot
    // but it should be included to the x-axis range.

    const auto& values = signal.SignalValues();
    if (values.GetSize() < 2) {
      continue;
    }
    const SignalValue& min = values.MasterMin();
    const SignalValue& max = values.MasterMax();
    if (!min.IsValid() || !max.IsValid()) {
      continue;
    }
    // If the master has a mixture of units, well bad luck.
    x_unit = project.GetMasterUnit();
    std::ostringstream xname;
    xname << project.GetMasterName();
    if (!x_unit.empty() ) {
      xname << " [" << x_unit << "]";
    }
    name_ = xname.str();
    description_ = signal.GetDescription();
    min_ = min.GetMasterValue();
    max_ = max.GetMasterValue();
  }


  if (project.GetIncludeZeroX()) {
    if (min_ > 0.0) {
      min_ = 0.0;
    }
    if (max_ < 0.0) {
      max_ = 0.0;
    }
  }

}

} // plot