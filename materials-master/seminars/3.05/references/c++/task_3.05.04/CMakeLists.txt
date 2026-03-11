cmake_minimum_required(VERSION 3.14)

project(
  task_3.05.04
  VERSION 1.0.0
  DESCRIPTION "Test programm for sem3.05."
  LANGUAGES CXX
)

add_executable(task_3.05.04)

target_compile_features(task_3.05.04 PRIVATE cxx_std_17)

target_compile_options(task_3.05.04 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.05.04
  PRIVATE
    main.cpp
)