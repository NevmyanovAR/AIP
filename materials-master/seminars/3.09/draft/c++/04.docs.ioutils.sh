#!/bin/bash
# Генерация HTML-документации только для библиотеки ioutils (Doxygen)
# Результат: docs/ioutils/index.html

cd "$(dirname "$0")"

if ! command -v doxygen &>/dev/null; then
  echo "Error: Doxygen is not installed."
  echo "Install with: sudo apt install doxygen"
  exit 1
fi

doxygen Doxyfile.ioutils
if [ $? -eq 0 ]; then
  echo "ioutils documentation generated: docs/ioutils/index.html"
  echo "Open in browser: file://$(pwd)/docs/ioutils/index.html"
else
  echo "Error generating documentation."
  exit 1
fi
