# =============================================================================
# Подбиблиотека ioutils_types
# =============================================================================
# Типы ввода/вывода: целые (ioint), вещественные (iofloat), строки (iostring).
# Зависит от ioutils_core (format, utils). Include-база: lib/ioutils.
# =============================================================================

add_library(ioutils_types SHARED ioint.cpp iofloat.cpp iostring.cpp)
target_include_directories(ioutils_types PUBLIC
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)
target_compile_features(ioutils_types PUBLIC cxx_std_17)
target_link_libraries(ioutils_types PUBLIC ioutils_core)
