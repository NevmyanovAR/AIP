# =============================================================================
# Подбиблиотека ioutils_trees
# =============================================================================
# Бинарное дерево поиска (БДП): ключ int, без шаблонов и STL vector.
# =============================================================================

add_library(ioutils_trees SHARED tree.cpp)
target_include_directories(ioutils_trees PUBLIC
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)
target_compile_features(ioutils_trees PUBLIC cxx_std_17)
