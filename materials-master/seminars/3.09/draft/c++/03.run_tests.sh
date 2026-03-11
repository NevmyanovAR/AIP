#!/bin/bash
# Запуск всех юнит-тестов (Google Test) через ctest.
# Требуется предварительная сборка: 01.build.sh

cd "$(dirname "$0")"

if [ ! -d build ]; then
  echo "Error: build directory not found. Run 01.build.sh first."
  exit 1
fi

cd build
ctest --output-on-failure -C Debug
exitcode=$?
cd ..
exit $exitcode
