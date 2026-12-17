/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#include <gtest/gtest.h>

#include <plot/enumconverter.h>
#include <plot/signal.h>

namespace plot {

TEST(TestEnumConverter, Properties) {
  EnumConverter enum_conv;
  EXPECT_FALSE(enum_conv.IsActive());
  EXPECT_FALSE(enum_conv.HasDefaultValue());
  enum_conv.SetDefaultValue("Olle");
  EXPECT_TRUE(enum_conv.IsActive());
  EXPECT_TRUE(enum_conv.HasDefaultValue());
}

TEST(TestEnumConverter, NoDefault) {
  const std::map<int64_t, std::string> enum_map = {{1,"Pelle"}, {2,"Nisse"}};

  EnumConverter enum_conv;
  enum_conv.SetEnumMap(enum_map);

  SignalValue value;
  value.SetDataType(SignalValueType::kInt);
  value.SetValue(0);

  enum_conv.ConvertValue(value, false);
  EXPECT_FALSE(value.IsValid());

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(1);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "Pelle");

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(2);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "Nisse");
}


TEST(TestEnumConverter, DefaultText) {
  const std::map<int64_t, std::string> enum_map = {{1,"Pelle"}, {2,"Nisse"}};
  const std::string default_value = "Olle";
  EnumConverter enum_conv;
  enum_conv.SetEnumMap(enum_map);
  enum_conv.SetDefaultValue(default_value);

  SignalValue value;
  value.SetDataType(SignalValueType::kInt);
  value.SetValue(0);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), default_value);

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(1);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "Pelle");

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(2);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "Nisse");
}

TEST(TestEnumConverter, DefaultScale) {
  const std::map<int64_t, std::string> enum_map = {{1,"Pelle"}, {2,"Nisse"}};
  const EnumScale default_scale = {1.0,2.0};
  EnumConverter enum_conv;
  enum_conv.SetEnumMap(enum_map);
  enum_conv.SetDefaultValue(default_scale);

  SignalValue value;
  value.SetDataType(SignalValueType::kInt);
  value.SetValue(0);

  enum_conv.ConvertValue(value, true);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kFloat);
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 1.0);

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(1);

  enum_conv.ConvertValue(value, false);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kString);
  EXPECT_EQ(value.GetValue<std::string>(), "Pelle");

  value.SetDataType(SignalValueType::kInt);
  value.SetValue(2);

  enum_conv.ConvertValue(value, true);
  EXPECT_TRUE(value.IsValid());
  EXPECT_EQ(value.GetDataType(), SignalValueType::kFloat);
  EXPECT_DOUBLE_EQ(value.GetValue<double>(), 5.0);
}

}
