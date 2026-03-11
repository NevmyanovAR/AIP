add_executable(task_3.07.05)

target_compile_features(task_3.07.05 PRIVATE cxx_std_17)

target_compile_options(task_3.07.05 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.07.05
  PRIVATE
    main.cpp
)

target_link_libraries(
  task_3.07.05
  PRIVATE
  ioutils
)

set_target_properties(
  task_3.07.05
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)