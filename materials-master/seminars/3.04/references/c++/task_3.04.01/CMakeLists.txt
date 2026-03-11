cmake_minimum_required(VERSION 3.14)

project(
  task_3.04.01
  VERSION 1.0.0
  DESCRIPTION "Test programm for sem3.04."
  LANGUAGES CXX
)

add_executable(task_3.04.01)

target_compile_features(task_3.04.01 PRIVATE cxx_std_17)

target_compile_options(task_3.04.01 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.04.01
  PRIVATE
    main.cpp
)

add_custom_target(
  format-fix
  COMMAND "${CMAKE_COMMAND}"
  -D "FORMAT_COMMAND=${FORMAT_COMMAND}-15"
  -D "PATTERNS=${FORMAT_PATTERNS}"
  -D FIX=YES
  -P "${PROJECT_SOURCE_DIR}/cmake/lint.cmake"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
  COMMENT "Fixing the code"
  VERBATIM
)