cmake_minimum_required(VERSION 3.14)

project(
  task_3.03.03                             # Имя проекта
  VERSION 1.0.0                            # Версия проекта: <major>.<minor>.<patch>
  DESCRIPTION "Test programm for sem3.03." # Краткое описание проекта
  LANGUAGES CXX                            # Используемый язык: C++
)

add_executable(task_3.03.03)

target_compile_features(task_3.03.03 PRIVATE cxx_std_17)

target_compile_options(task_3.03.03 PRIVATE
  $<$<CONFIG:Debug>:-g -O0>
)

target_sources(task_3.03.03
  PRIVATE                         # Уровень видимости: файл только для этой цели
    main.cpp                      # Физический путь к исходному файлу
)