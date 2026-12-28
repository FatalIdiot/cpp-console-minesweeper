rmdir /s /q "./build"
cmake -S . -B build
cmake --build build --target Minesweeper --parallel
cd build/Debug
Minesweeper
cd ../..