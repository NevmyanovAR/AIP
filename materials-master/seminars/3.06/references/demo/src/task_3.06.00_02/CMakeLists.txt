add_executable(task_3.06.00_02)

target_compile_features(task_3.06.00_02 PRIVATE cxx_std_17)

target_compile_options(task_3.06.00_02 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.06.00_02
  PRIVATE
    main.cpp ../../lib/ioutils/ioutils.cpp
)

set_target_properties(
  task_3.06.00_02
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)