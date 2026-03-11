# =============================================================================
# Задание 3.09.03 — Рекурсия (уровень 3): сумма цифр, проверка палиндрома
# =============================================================================
# Исходники: main.cpp (демо), recursion.cpp + recursion.hpp (логика).
# Тесты для этих функций собираются отдельно в test/task_3.09.03 (task_3.09.03_tests).
# Не использует ioutils.
# =============================================================================

add_executable(task_3.09.03)
target_compile_features(task_3.09.03 PRIVATE cxx_std_17)
target_compile_options(task_3.09.03 PRIVATE $<$<CONFIG:Debug>:-g -O0>)
target_sources(task_3.09.03 PRIVATE main.cpp recursion.cpp)
target_link_libraries(task_3.09.03 PRIVATE ioutils)
set_target_properties(task_3.09.03 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
