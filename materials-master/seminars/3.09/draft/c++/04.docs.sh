#!/bin/bash
# Генерация HTML-документации библиотеки ioutils (Doxygen)
# Результат: docs/html/index.html

cd "$(dirname "$0")"

if ! command -v doxygen &>/dev/null; then
  echo "Error: Doxygen is not installed."
  echo "Install with: sudo apt install doxygen"
  exit 1
fi

doxygen Doxyfile
if [ $? -eq 0 ]; then
  echo "Documentation generated: docs/html/index.html"
  echo "Open in browser: file://$(pwd)/docs/html/index.html"
else
  echo "Error generating documentation."
  exit 1
fi
