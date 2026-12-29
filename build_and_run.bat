rmdir /s /q "./build"
cmake -S . -B build
cmake --build build --target Minesweeper --parallel --config Release
cd build/Release
Minesweeper
cd ../..