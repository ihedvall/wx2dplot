/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include "plot/sinusproject.h"

#include <array>
#include <numbers>
#include <cmath>
#include <chrono>

using namespace std::chrono;
namespace {

double SinusValue(size_t index) {
  return 10 * std::sin((static_cast<double>(index) / 360.0) *
                         (2.0 * std::numbers::pi));
}
double CosinusValue(size_t index) {
  return 10 * std::cos((static_cast<double>(index) / 360.0) *
                         (2.0 * std::numbers::pi));
}

}
namespace plot {

SinusProject::SinusProject()
: Project() {
  SetName("Sinus Demo Project");
  SetDescription("This is a demo project for a sinus wave");
  const auto now =
    time_point_cast<nanoseconds>(system_clock::now());
  SetUtcBaseTime(static_cast<uint64_t>(now.time_since_epoch().count()));
  {
    Signal master;
    master.SetType(SignalValueType::kFloat);
    master.SetSelected(true);
    master.SetActive(false);
    master.SetName("Time");
    master.SetUnit("s");
    master.SetMaster(true);
    master.SetMasterName("Time");
    master.SetPrecision(3);

    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      auto& signal_value = value_list[index];
      signal_value.SetValue(sample_time, sample_time, true);
      sample_time += 0.01;
    }
    master.SignalValues().AttachValues(value_list);
    AddSignal(master);
  }
  {
    Signal sinus;
    sinus.SetType(SignalValueType::kFloat);
    sinus.SetSelected(true);
    sinus.SetActive(true);
    sinus.SetName("Sinus");
    sinus.SetDescription("This is a sinus wave");
    sinus.SetUnit("V");
    sinus.SetMasterName("Time");

    sinus.SetMin(-10.0);
    sinus.SetMax(10.0);
    sinus.SetPrecision(2);


    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      const double value = SinusValue(index);
      auto& signal_value = value_list[index];
      signal_value.SetValue(value, sample_time, true);
      sample_time += 0.01;
    }
    sinus.SignalValues().AttachValues(value_list);
    AddSignal(sinus);
  }
  {
    Signal cosinus;
    cosinus.SetType(SignalValueType::kFloat);
    cosinus.SetSelected(true);
    cosinus.SetActive(false);
    cosinus.SetName("Cosinus");
    cosinus.SetDescription("This is a cosinus wave");
    cosinus.SetUnit("V");
    cosinus.SetMasterName("Time");

    cosinus.SetMin(-10.0);
    cosinus.SetMax(10.0);
    cosinus.SetPrecision(2);

    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      const double value = CosinusValue(index);
      auto& signal_value = value_list[index];
      signal_value.SetValue(value, sample_time, true);
      sample_time += 0.01;
    }
    cosinus.SignalValues().AttachValues(value_list);
    AddSignal(cosinus);
  }
  {
    Signal text;
    text.SetType(SignalValueType::kString);
    text.SetSelected(true);
    text.SetActive(false);
    text.SetName("Text Value");
    text.SetDescription("This is a text value");
    text.SetMasterName("Time");

    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      SignalValue& signal_value = value_list[index];
      std::ostringstream value;
      value << "Degree " << index;
      signal_value.SetDataType(SignalValueType::kString);
      signal_value.SetValue(value.str());;
      signal_value.SetMasterValue(sample_time);
      signal_value.SetValid(true);
      sample_time += 0.01;
    }
    text.SignalValues().AttachValues(value_list);
    AddSignal(text);
  }
  {
    Signal byte_array;
    byte_array.SetType(SignalValueType::kByteArray);
    byte_array.SetSelected(true);
    byte_array.SetActive(false);
    byte_array.SetName("Array Value");
    byte_array.SetDescription("This is an array value");
    byte_array.SetMasterName("Time");

    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      SignalValue& signal_value = value_list[index];
      std::vector<uint8_t> can_data{0x00, 0x01, 0x02, 0x03, 0x0A, 0xAA, 0xFE, 0xFF};
      signal_value.SetDataType(SignalValueType::kByteArray);
      signal_value.SetValue(can_data);;
      signal_value.SetMasterValue(sample_time);
      signal_value.SetValid(true);
      sample_time += 0.01;
    }
    byte_array.SignalValues().AttachValues(value_list);
    AddSignal(byte_array);
  }
  {
    Signal bool_value;
    bool_value.SetType(SignalValueType::kBoolean);
    bool_value.SetSelected(true);
    bool_value.SetActive(false);
    bool_value.SetName("Boolean Value");
    bool_value.SetDescription("This is a boolean value");
    bool_value.SetMasterName("Time");

    bool_value.SetMin(0);
    bool_value.SetMax(1);

    std::array<SignalValue, 360> value_list {};
    double sample_time = 0.0;
    for (size_t index = 0; index < 360; ++index) {
      SignalValue& signal_value = value_list[index];
      signal_value.SetDataType(SignalValueType::kBoolean);
      signal_value.SetValue(index % 2 == 0);;
      signal_value.SetMasterValue(sample_time);
      signal_value.SetValid(true);
      sample_time += 0.01;
    }
    bool_value.SignalValues().AttachValues(value_list);
    AddSignal(bool_value);
  }
  SortSignals();
}

} // plot