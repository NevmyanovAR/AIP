#!/bin/bash

echo "Configuring the project using CMake..."
cmake -B ./build -S .

echo "Running the build using all available cores..."
cmake --build ./build -j $(nproc) --config Debug

echo "The build is completed."