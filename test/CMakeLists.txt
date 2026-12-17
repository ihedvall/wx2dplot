# Copyright 2026 Ingemar Hedvall
# SPDX-License-Identifier: MIT
include(GoogleTest)

project(Test2DPlot VERSION 1.0
        DESCRIPTION "Google unit tests for the util library"
        LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)

add_executable(test_2dplot
               test_signalvalue.cpp
        test_signalvaluelist.cpp
        test_signal.cpp
        test_enum.cpp)

target_include_directories(test_2dplot PRIVATE ../include)
target_include_directories(test_2dplot PRIVATE ../src)

target_link_libraries(test_2dplot PRIVATE Boost::headers )
target_link_libraries(test_2dplot PRIVATE wxWidgets::wxWidgets)
target_link_libraries(test_2dplot PRIVATE GTest::gtest_main)
target_link_libraries(test_2dplot PRIVATE wxmathplot_static)
target_link_libraries(test_2dplot PRIVATE wx2dplot)

gtest_discover_tests(test_2dplot)

