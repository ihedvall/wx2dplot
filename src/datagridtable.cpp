/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/datagridtable.h"

#include <iomanip>
#include <locale>

namespace {
std::string ByteArrayToString(const std::vector<uint8_t>& value_v) {
  std::ostringstream temp;
  temp.imbue(std::locale::classic());
  for (size_t index = 0; index < value_v.size(); ++index) {
    if (const bool space = index > 0 && index % 4 == 0; space) {
      temp << " ";
    }
    temp << std::hex << std::uppercase << std::setfill('0')
         << std::setw(2) << static_cast<int>(value_v[index]);
  }
  return temp.str();
}

}
namespace plot {

void DataGridTable::SetProject(Project* project) {
  project_ = project;
  sorted_list_.clear();
  if (project_ == nullptr) {
    return;
  }
  CreateSignalList();
}

void DataGridTable::CreateSignalList() {
  sorted_list_.clear();
  if (project_ == nullptr) {
    return;
  }
  const auto& signals = project_->GetSignals();
  std::deque<const Signal*> signal_list;
  std::deque<const Signal*> master_list;
  for (const Signal& signal : signals) {
    if (signal.IsMaster()) {
      master_list.emplace_back(&signal);
    } else {
      signal_list.emplace_back(&signal);
    }
  }
  // Make the sorted list with master and its signals followed by next
  // masters and its signals. At the end add signals without masters

  for (const Signal* master : master_list) {
    if (master == nullptr) {
      continue;
    }
    const std::string& master_name = master->GetName();
    const std::string& master_source = master->GetSource();
    sorted_list_.emplace_back(master);
    for (auto itr = signal_list.begin();
              itr != signal_list.end(); /* No ++itr here */ ) {
      const Signal* signal = *itr;
      if (signal == nullptr) {
        itr = signal_list.erase(itr);
        continue;
      }

      if (signal->GetMasterName() == master_name &&
          signal->GetMasterSource() == master_source) {
        sorted_list_.emplace_back(signal);
        itr = signal_list.erase(itr);
        continue;
      }
     ++itr;
    }
  }

  // Add signals without any master signal
  for (const Signal* signal : signal_list) {
    if (signal == nullptr) {
      continue;
    }
    sorted_list_.emplace_back(signal);
  }

}

int DataGridTable::GetNumberRows() {
  size_t nof_rows = 0;
  for (const auto* signal : sorted_list_) {
    if (signal == nullptr) {
      continue;
    }
    const SignalValueList& values = signal->SignalValues();
    nof_rows = std::max(nof_rows, values.GetSize());
  }
  return static_cast<int>(nof_rows);
}

int DataGridTable::GetNumberCols() {
  // The first row is always the sample number
  return sorted_list_.empty() ? 0 : static_cast<int>(sorted_list_.size() + 1);
}

wxString DataGridTable::GetValue(int row, int col) {

  if (col == 0) {
    return std::to_wstring(row);
  }
  --col;
  const auto index = static_cast<size_t>(col);
  const auto sample = static_cast<size_t>(row);
  if (index >= sorted_list_.size()) {
    return {};
  }

  const Signal* signal = sorted_list_[index];
  if (signal == nullptr) {
    return {};
  }
  const SignalValueList& value_list = signal->SignalValues();
  if (sample >= value_list.GetSize()) {
    return {};
  }
  const SignalValue& value = value_list.GetValueByIndex(sample);
  if (!value.IsValid()) {
    return {L"*"};
  }
  switch (value.GetDataType()) {
    case SignalValueType::kInt:
      return {std::to_wstring(value.GetValue<int64_t>())};

    case SignalValueType::kUInt:
      return {std::to_wstring(value.GetValue<uint64_t>())};

    case SignalValueType::kFloat: {
      const auto value_f = value.GetValue<double>();
      const int precision = signal->GetPrecision();
      return wxString::FromDouble(value_f, precision);
    }

    case SignalValueType::kString: {
      const auto value_s = value.GetValue<std::string>();
      return wxString::FromUTF8(value_s);
    }

    case SignalValueType::kByteArray: {
      const auto value_v =
        value.GetValue<std::vector<uint8_t>>();
      const std::string value_s = ByteArrayToString(value_v);
      return {wxString::FromUTF8(value_s)};
    }

    case SignalValueType::kBoolean: {
      const auto value_b = value.GetValue<bool>();
      return { value_b ? L"True" : L"False" };
    }

    default:
      break;;
  }
  return {};

}

void DataGridTable::SetValue(int row, int col, const wxString& value) {
}

wxString DataGridTable::GetCornerLabelValue() const {
  return {};
}

wxString DataGridTable::GetRowLabelValue(int row) {
  const auto sample = static_cast<size_t>(row);
  return {std::to_wstring(sample)};
}

wxString DataGridTable::GetColLabelValue(int col) {
  if (col == 0) {
    return {L"Sample"};
  }
  --col;
  const auto index = static_cast<size_t>(col);
  if (index >= sorted_list_.size()) {
    return {};
  }

  if (const Signal* signal = sorted_list_[index]; signal != nullptr) {
    std::ostringstream name;
    name << signal->GetName();
    if (const std::string& unit = signal->GetUnit(); !unit.empty()) {
      name << " [" << unit << "]";
    }
    return wxString::FromUTF8(name.str());
  }

  return {};
}


} // plot