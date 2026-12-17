/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include <gtest/gtest.h>

#include <plot/signalvalue.h>

namespace plot {
TEST(TestSignalValue, Properties) {
  SignalValue value;

  EXPECT_FALSE(value.IsUpdated());
  value.SetUpdated(true);
  EXPECT_TRUE(value.IsUpdated());
  value.SetUpdated(false);
  EXPECT_FALSE(value.IsUpdated());

  EXPECT_FALSE(value.IsValid());
  value.SetValid(true);
  EXPECT_TRUE(value.IsValid());
  value.SetValid(false);
  EXPECT_FALSE(value.IsValid());

  EXPECT_EQ(value.GetDataType(), SignalValueType::kUndefined);
  value.SetDataType(SignalValueType::kInt);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kInt);
  value.SetDataType(SignalValueType::kUInt);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kUInt);
  value.SetDataType(SignalValueType::kFloat);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kFloat);
  value.SetDataType(SignalValueType::kString);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  value.SetDataType(SignalValueType::kByteArray);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kByteArray);
  value.SetDataType(SignalValueType::kBoolean);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kBoolean);

  value.SetDataType(SignalValueType::kUndefined);
  value.SetValue(-1.23);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kFloat);
  const auto value_d = value.GetValue<double>();
  EXPECT_DOUBLE_EQ(value_d, -1.23);

  value.SetValue(1.23F);
  EXPECT_EQ(value.GetDataType(), SignalValueType::kFloat);
  const auto value_f = value.GetValue<float>();
  EXPECT_FLOAT_EQ(value_f, 1.23F);

  value.SetMasterValue(11.22);
  const double master = value.GetMasterValue();
  EXPECT_DOUBLE_EQ(master, 11.22);

  value.SetValue(3.33,22.33, true);
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 3.33);
  EXPECT_DOUBLE_EQ(value.GetMasterValue(), 22.33);
  EXPECT_TRUE(value.IsValid());

  float value_float = 0.0F;
  double master_value = 0.0;
  const bool valid = value.GetValue(value_float, master_value);
  EXPECT_FLOAT_EQ(value_float, 3.33F);
  EXPECT_DOUBLE_EQ(master_value, 22.33);
  EXPECT_TRUE(valid);


}

TEST(TestSignalValue, GetValueInt) {
  SignalValue value(SignalValueType::kInt);
  EXPECT_EQ(value.GetValue<std::string>(), "0");
  EXPECT_FALSE(value.IsValid());

  value.SetValue(-12);
  EXPECT_DOUBLE_EQ(value.GetValue<int>(), -12);
  EXPECT_FLOAT_EQ(value.GetValue<float>(), -12.0F);
  EXPECT_EQ(value.GetValue<std::string>(), "-12");
}

TEST(TestSignalValue, GetValueUInt) {
  SignalValue value(SignalValueType::kUInt);
  EXPECT_EQ(value.GetValue<std::string>(), "0");
  EXPECT_FALSE(value.IsValid());

  value.SetValue(12);
  EXPECT_DOUBLE_EQ(value.GetValue<uint64_t>(), 12);
  EXPECT_FLOAT_EQ(value.GetValue<float>(), 12.0F);
  EXPECT_EQ(value.GetValue<std::string>(), "12");
}

TEST(TestSignalValue, GetValueFloat) {
  SignalValue value(SignalValueType::kFloat);
  EXPECT_EQ(value.GetValue<std::string>(), "0");
  EXPECT_FALSE(value.IsValid());

  value.SetValue(1.25);
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 1.25);
  EXPECT_FLOAT_EQ(value.GetValue<float>(), 1.25F);
  EXPECT_EQ(value.GetValue<std::string>(), "1.25");

  value.SetValue(1.0/3.0);
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 1.0/3.0);
  EXPECT_FLOAT_EQ(value.GetValue<float>(), 1.0F/3.0F);

  const auto value_string = value.GetValue<std::string>();
  std::cout << value_string << std::endl;
  const auto value_double = value.GetValue<double>();
  EXPECT_DOUBLE_EQ(value_double, 1.0/3.0);
}

TEST(TestSignalValue, GetValueString) {
  SignalValue value(SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "");
  EXPECT_FALSE(value.IsValid());

  value.SetValue("1.25");
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 1.25);
  EXPECT_FLOAT_EQ(value.GetValue<float>(), 1.25F);
  EXPECT_EQ(value.GetValue<std::string>(), "1.25");
}

TEST(TestSignalValue, GetValueByteArray) {
  SignalValue value(SignalValueType::kByteArray);
  EXPECT_EQ(value.GetValue<std::vector<uint8_t>>(), std::vector<uint8_t>());
  EXPECT_FALSE(value.IsValid());

  const std::vector<uint8_t> source = {1,2,3,4, 5,6, 7, 8, 0xAA, 0xBB};

  value.SetValue(source);
  EXPECT_EQ(value.GetValue<std::vector<uint8_t>>(), source);
  const std::string value_string = value.GetValue<std::string>();
  EXPECT_EQ(value_string, "01020304 05060708 AABB");
}

TEST(TestSignalValue, GetValueBoolean) {
  SignalValue value(SignalValueType::kBoolean);
  EXPECT_EQ(value.GetValue<bool>(), false);
  EXPECT_FALSE(value.IsValid());

  value.SetValue(true);
  EXPECT_EQ(value.GetValue<bool>(), true);
  value.SetValue(false);
  EXPECT_EQ(value.GetValue<bool>(), false);

  value.SetValue(1);
  EXPECT_EQ(value.GetValue<bool>(), true);
  value.SetValue(0);
  EXPECT_EQ(value.GetValue<bool>(), false);

  value.SetValue(1.0);
  EXPECT_EQ(value.GetValue<bool>(), true);
  value.SetValue(0.0);
  EXPECT_EQ(value.GetValue<bool>(), false);

  value.SetValue("True");
  EXPECT_EQ(value.GetValue<bool>(), true);
  value.SetValue("False");
  EXPECT_EQ(value.GetValue<bool>(), false);

  value.SetValue(true);
  EXPECT_EQ(value.GetValue<std::string>(), "True");
  value.SetValue(false);
  EXPECT_EQ(value.GetValue<std::string>(), "False");
}
}