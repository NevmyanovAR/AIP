add_library(
  ioutils STATIC
  ioutils.cpp
)

target_include_directories(
  ioutils PUBLIC
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)

set_target_properties(
  ioutils
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)