# =============================================================================
# Подбиблиотека ioutils_core
# =============================================================================
# Ядро ioutils: форматирование вывода (format.hpp), утилиты (utils.hpp/utils.cpp),
# например printTitle, printMessage. Не зависит от других подбиблиотек.
# Include-база: lib/ioutils (включения в коде: core/utils.hpp, core/format.hpp).
# =============================================================================

add_library(ioutils_core SHARED utils.cpp)
target_include_directories(ioutils_core PUBLIC
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/lib/ioutils>
)
target_compile_features(ioutils_core PUBLIC cxx_std_17)
