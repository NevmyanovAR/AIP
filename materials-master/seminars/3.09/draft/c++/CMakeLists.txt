# =============================================================================
# Корневой CMakeLists.txt — семинар 3.09 (рекурсия, юнит-тесты, бинарное дерево)
# =============================================================================
# Сборка: из каталога references/c++ выполнить:
#   cmake -B build -S .
#   cmake --build build
# Запуск программ: build/bin/task_3.09.0x
# Запуск тестов: ctest -C Debug (из каталога build) или скрипт 03.run_tests
# =============================================================================

cmake_minimum_required(VERSION 3.14)

project(
  sem_3.09
  VERSION 1.0.0
  DESCRIPTION "Recursion, unit tests (GTest), binary tree — sem 3.09"
  LANGUAGES CXX
)

# Стандарт C++ для всего проекта
set(CMAKE_CXX_STANDARD 17)

# -----------------------------------------------------------------------------
# Google Test — подключается через FetchContent при первой конфигурации
# (требуется доступ в интернет). Используется в тестах task_3.09.03_tests и trees_tests.
# -----------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)
# На Windows избегает конфликтов с CRT при линковке GTest
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Включает поддержку CTest (add_test, ctest)
enable_testing()

# -----------------------------------------------------------------------------
# Подпроекты: библиотека ioutils (lib), исполняемые задачи (src), тесты (test)
# -----------------------------------------------------------------------------
add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(test)
