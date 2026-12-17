/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
#include <gtest/gtest.h>

#include <plot/signal.h>

namespace plot {
TEST(TestSignal, Properties) {
  Signal signal;

  EXPECT_FALSE(signal.IsSelected());
  signal.SetSelected(true);
  EXPECT_TRUE(signal.IsSelected());
  signal.SetSelected(false);
  EXPECT_FALSE(signal.IsSelected());

  EXPECT_FALSE(signal.IsActive());
  signal.SetActive(true);
  EXPECT_TRUE(signal.IsActive());
  signal.SetActive(false);
  EXPECT_FALSE(signal.IsActive());

  EXPECT_EQ( signal.GetType(), SignalValueType::kUndefined);
  signal.SetType(SignalValueType::kFloat);
  EXPECT_EQ( signal.GetType(), SignalValueType::kFloat);
  EXPECT_EQ(signal.SignalValues().GetType(), SignalValueType::kFloat);

  EXPECT_EQ(signal.GetName(), "");
  signal.SetName("Test");
  EXPECT_EQ(signal.GetName(), "Test");

  EXPECT_EQ(signal.GetDescription(), "");
  signal.SetDescription("Desc");
  EXPECT_EQ(signal.GetDescription(), "Desc");

  EXPECT_EQ(signal.GetUnit(), "");
  signal.SetUnit("km/h");
  EXPECT_EQ(signal.GetUnit(), "km/h");

  EXPECT_EQ(signal.GetSource(), "");
  signal.SetSource("Source");
  EXPECT_EQ(signal.GetSource(), "Source");

  EXPECT_DOUBLE_EQ(signal.GetMin(),signal.GetMax());
  signal.SetMin(-10);
  EXPECT_DOUBLE_EQ(signal.GetMin(),-10);
  signal.SetMax(10);
  EXPECT_DOUBLE_EQ(signal.GetMax(),10);

  EXPECT_FALSE(signal.GetHighWarning().has_value());
  signal.SetHighWarning(8);
  EXPECT_TRUE(signal.GetHighWarning().has_value());
  EXPECT_DOUBLE_EQ(signal.GetHighWarning().value(),8);

  EXPECT_FALSE(signal.IsMaster());
  signal.SetMaster(true);
  EXPECT_TRUE(signal.IsMaster());
  signal.SetMaster(false);
  EXPECT_FALSE(signal.IsMaster());

  EXPECT_EQ(signal.GetPrecision(), -1);
  signal.SetPrecision(2);
  EXPECT_EQ(signal.GetPrecision(), 2);
  signal.SetPrecision(-1);
  EXPECT_EQ(signal.GetPrecision(), -1);

  EXPECT_EQ(signal.GetMasterName(), "");
  signal.SetMasterName("Master");
  EXPECT_EQ(signal.GetMasterName(), "Master");

  EXPECT_EQ(signal.GetMasterSource(), "");
  signal.SetMasterSource("MasterSource");
  EXPECT_EQ(signal.GetMasterSource(), "MasterSource");

  EXPECT_EQ(signal.GetUserObject<Signal>(), nullptr);
  signal.SetUserObject(&signal);
  EXPECT_EQ(signal.GetUserObject<Signal>(), &signal);
  signal.SetUserObject<Signal>(nullptr);
  EXPECT_EQ(signal.GetUserObject<Signal>(), nullptr);
}

}