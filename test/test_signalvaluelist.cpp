/*
* Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */

#include <gtest/gtest.h>

#include <plot/signalvalue.h>
#include "plot/signalvaluelist.h"

using ByteArray = std::vector<uint8_t>;

namespace plot {


TEST(TestSignalValueList, Properties) {
  SignalValueList list;

  EXPECT_FALSE(list.IsUpdated());
  list.SetUpdated(true);
  EXPECT_TRUE(list.IsUpdated());
  list.SetUpdated(false);
  EXPECT_FALSE(list.IsUpdated());

  EXPECT_EQ(list.GetType(), SignalValueType::kUndefined);
  list.SetType(SignalValueType::kFloat);
  EXPECT_EQ(list.GetType(), SignalValueType::kFloat);

  EXPECT_EQ(list.Min().GetValue<double>(), list.Max().GetValue<double>());
  EXPECT_DOUBLE_EQ(list.Average().GetValue<double>(), 0.0);
  EXPECT_EQ(list.MasterMin().GetValue<double>(), list.MasterMax().GetValue<double>());

  EXPECT_EQ(list.GetSize(), 0);
  EXPECT_TRUE(list.IsEmpty());
  list.SetType(SignalValueType::kFloat);
  list.SetSize(100);
  EXPECT_EQ(list.GetSize(), 100);
  EXPECT_FALSE(list.IsEmpty());
  SignalValue sample = list.GetValueByMaster(10);
  EXPECT_EQ(sample.GetDataType(), SignalValueType::kFloat);

  const SignalValue last(1.23, 34, true);
  list.SetLastValue(last);
  EXPECT_TRUE(list.IsLastUpdated());
  EXPECT_EQ(list.GetSize(), 100);
  SignalValue last1 = list.GetLastValue();
  EXPECT_DOUBLE_EQ(last1.GetValue<double>(), 1.23 );
  EXPECT_FALSE(list.IsLastUpdated());

  list.Clear();
  EXPECT_EQ(list.GetSize(), 0);
  EXPECT_TRUE(list.IsEmpty());

}

TEST(TestSignalValueList, AttachInt) {
  const std::vector<int> values {1, 2, 3, 4, 5};
  const std::vector<double> masters {0.0, 0.1, 0.2, 0.3, 0.4};
  const std::vector<bool> valids {true, false, true, false, true};
  SignalValueList list;
  list.SetType(SignalValueType::kInt);
  list.AttachValues(values, masters, valids);
  EXPECT_EQ(list.GetSize(), 5);
  EXPECT_EQ(list.GetType(), SignalValueType::kInt);
  EXPECT_EQ(list.Min().GetValue<int>(), 1);
  EXPECT_EQ(list.Max().GetValue<int>(), 5);
  EXPECT_EQ(list.Average().GetValue<int>(), 3);

  for (size_t sample = 0; sample < 5; ++sample) {
    EXPECT_EQ(list.GetValueByIndex(sample).GetValue<int>(), values[sample]);
    const double master_value = list.GetValueByIndex(sample).GetMasterValue();
    EXPECT_EQ(list.GetValueByMaster(master_value).GetValue<int>(), values[sample]);
    EXPECT_EQ(list.GetValueByIndex(sample).IsValid(), valids[sample]);
  }
}

TEST(TestSignalValueList, AttachString) {
  const std::vector<std::string> values {"1", "2", "3", "4", "5"};
  const std::vector<double> masters {0.0, 0.1, 0.2, 0.3, 0.4};
  const std::vector<bool> valids {true, false, true, false, true};
  SignalValueList list;
  list.SetType(SignalValueType::kString);
  list.AttachValues(values, masters, valids);
  EXPECT_EQ(list.GetSize(), 5);
  EXPECT_EQ(list.GetType(), SignalValueType::kString);
  // EXPECT_EQ(list.Min().GetValue<int>(), 1);
  // EXPECT_EQ(list.Max().GetValue<int>(), 5);
  // EXPECT_EQ(list.Average().GetValue<int>(), 3);

  for (size_t sample = 0; sample < 5; ++sample) {
    EXPECT_EQ(list.GetValueByIndex(sample).GetValue<std::string>(), values[sample]);
    const double master_value = list.GetValueByIndex(sample).GetMasterValue();
    EXPECT_EQ(list.GetValueByMaster(master_value).GetValue<std::string>(), values[sample]);
    EXPECT_EQ(list.GetValueByIndex(sample).IsValid(), valids[sample]);
  }
}

TEST(TestSignalValueList, AttachVector) {
  const std::vector<ByteArray> values {{1}, {2}, {3}, {4}, {5}};
  const std::vector<double> masters {0.0, 0.1, 0.2, 0.3, 0.4};
  const std::vector<bool> valids {true, false, true, false, true};
  SignalValueList list;
  list.SetType(SignalValueType::kByteArray);
  list.AttachValues(values, masters, valids);
  EXPECT_EQ(list.GetSize(), 5);
  EXPECT_EQ(list.GetType(), SignalValueType::kByteArray);
  // EXPECT_EQ(list.Min().GetValue<int>(), 1);
  // EXPECT_EQ(list.Max().GetValue<int>(), 5);
  // EXPECT_EQ(list.Average().GetValue<int>(), 3);

  for (size_t sample = 0; sample < 5; ++sample) {
    EXPECT_EQ(list.GetValueByIndex(sample).GetValue<ByteArray>(), values[sample]);
    const double master_value = list.GetValueByIndex(sample).GetMasterValue();
    EXPECT_EQ(list.GetValueByMaster(master_value).GetValue<ByteArray>(), values[sample]);
    EXPECT_EQ(list.GetValueByIndex(sample).IsValid(), valids[sample]);
  }
}
}
