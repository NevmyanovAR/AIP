# =============================================================================
# Юнит-тесты для задания 3.09.03 (рекурсия: digitSum, isPalindrome и др.)
# =============================================================================
# Тесты подключают recursion.hpp из src/task_3.09.03 и линкуют recursion.cpp,
# чтобы не тянуть ioutils. GTest предоставляет main() (gtest_main).
# Регистрация в CTest: add_test — позволяет запускать через ctest.
# =============================================================================

set(SRC_TASK_DIR ${CMAKE_SOURCE_DIR}/src/task_3.09.03)

add_executable(task_3.09.03_tests)
target_compile_features(task_3.09.03_tests PRIVATE cxx_std_17)
target_sources(task_3.09.03_tests
  PRIVATE
    test_task_3.09.03.cpp
    ${SRC_TASK_DIR}/recursion.cpp
)
# Чтобы тесты видели recursion.hpp из каталога задачи
target_include_directories(task_3.09.03_tests PRIVATE ${SRC_TASK_DIR})
target_link_libraries(task_3.09.03_tests PRIVATE GTest::gtest_main)
set_target_properties(task_3.09.03_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
add_test(NAME task_3.09.03_tests COMMAND task_3.09.03_tests)
