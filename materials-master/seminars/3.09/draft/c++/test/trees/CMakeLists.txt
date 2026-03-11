# =============================================================================
# Юнит-тесты для библиотеки trees (tree.hpp / tree.cpp)
# =============================================================================
# Полное тестирование БДП: вставка (в т.ч. insertDuplicates), размер, обходы,
# поиск, высота, освобождение. Подключает ioutils (дерево из lib/ioutils/trees).
# =============================================================================

add_executable(trees_tests)
target_compile_features(trees_tests PRIVATE cxx_std_17)
target_sources(trees_tests PRIVATE test_tree.cpp)
target_link_libraries(trees_tests PRIVATE GTest::gtest_main ioutils)
set_target_properties(trees_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
add_test(NAME trees_tests COMMAND trees_tests)
