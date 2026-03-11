# =============================================================================
# Задание 3.09.01 — Рекурсия (уровень 1): сумма массива, факториал
# =============================================================================
# Использует ioutils для вывода заголовка (printTitle). Один исходник: main.cpp.
# =============================================================================

add_executable(task_3.09.01)

target_compile_features(task_3.09.01 PRIVATE cxx_std_17)

# В Debug: отладочная информация, без оптимизации
target_compile_options(task_3.09.01 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.09.01
  PRIVATE
    main.cpp
)

target_link_libraries(
  task_3.09.01
  PRIVATE
  ioutils
)

# Исполняемый файл в build/bin (удобно для скриптов 02.run)
set_target_properties(
  task_3.09.01
  PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
