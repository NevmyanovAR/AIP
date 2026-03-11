# =============================================================================
# Задание 3.09.02 — Рекурсия (уровень 2): степень a^n, числа Фибоначчи
# =============================================================================
# Не использует ioutils. Один исходник: main.cpp.
# =============================================================================

add_executable(task_3.09.02)
target_compile_features(task_3.09.02 PRIVATE cxx_std_17)
target_compile_options(task_3.09.02 PRIVATE $<$<CONFIG:Debug>:-g -O0>)
target_sources(task_3.09.02 PRIVATE main.cpp)
target_link_libraries(task_3.09.02 PRIVATE ioutils)
set_target_properties(task_3.09.02 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
