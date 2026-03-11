# =============================================================================
# Библиотека ioutils — сборка из подбиблиотек
# =============================================================================
# Структура: core, trees, types, lists — отдельные SHARED-библиотеки;
# ioutils — INTERFACE-цель, объединяющая их и экспортирующая единый include
# и линковку. Потребители подключают только ioutils (target_link_libraries).
#
# Порядок add_subdirectory: core первым (от него зависят types и lists),
# trees без зависимостей, затем types и lists.
# =============================================================================

# Подбиблиотеки (независимые цели)
add_subdirectory(core)
add_subdirectory(trees)
add_subdirectory(types)
add_subdirectory(lists)

# -----------------------------------------------------------------------------
# Верхняя библиотека ioutils — INTERFACE (без своих исходников)
# При линковке ioutils потребитель получает: include-путь и все четыре подбиблиотеки
# -----------------------------------------------------------------------------
add_library(ioutils INTERFACE)
target_include_directories(ioutils INTERFACE
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)
target_link_libraries(ioutils INTERFACE
  ioutils_core
  ioutils_trees
  ioutils_types
  ioutils_lists
)
set_target_properties(
  ioutils
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)