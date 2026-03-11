# =============================================================================
# Подбиблиотека ioutils_lists
# =============================================================================
# Списковые структуры: узел (node.hpp), стек (stack), очередь (queue).
# Зависит от ioutils_core (format, utils). Include-база: lib/ioutils.
# =============================================================================

add_library(ioutils_lists SHARED stack.cpp queue.cpp)
target_include_directories(ioutils_lists PUBLIC
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)
target_compile_features(ioutils_lists PUBLIC cxx_std_17)
target_link_libraries(ioutils_lists PUBLIC ioutils_core)
