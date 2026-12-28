# Voxelith

Starting point: PixelGrid (Milestone 1).

# Pixel World • Milestone 1

## Build together

Use CMake 3.20+ and a C++17 compiler. CMake downloads and builds SDL2 on the first configure/build, so stay online and allow a few minutes.

**Windows** — Install Visual Studio 2022 Community with Desktop development with C++ and C++ CMake tools for Windows. Open Developer PowerShell for VS 2022 in the repository root containing CMakeLists.txt.

~~~powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --parallel 4
.\build\Release\PixelGrid.exe
~~~

**Windows (MSYS2 UCRT64)** — In an MSYS2 UCRT64 shell, install GCC, CMake and Ninja, then run from the repository root:

~~~sh
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
./build/PixelGrid.exe
~~~

Use a fresh build directory when switching generators.

**Linux / macOS** — Use a desktop session with CMake, Make and GCC or Clang. On Ubuntu install build-essential, cmake and libx11-dev before configuring. On macOS use Xcode Command Line Tools and CMake.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
./build/PixelGrid
~~~

After editing, save, close the running program, repeat the build command and launch again. If CMake cannot find the source, check that your terminal folder contains CMakeLists.txt. If the download fails, restore connectivity and repeat configuration.

## Read main.cpp together

1. Start at main(). SDL creates a window and a renderer. The renderer draws into the window.
2. Find the outer loop. Each pass processes pending events, draws one frame and pauses briefly. The inner loop drains the event queue. Held keys use system key repeat.
3. Trace D through handleKey. Camera& refers to the original camera. Passing a copy would discard the movement when the function returns.
4. Camera keeps its position private. move() limits the visible rectangle to the world. With 64 columns and 32 visible, the largest left coordinate is 32. This shows columns 32 through 63.
5. draw() reads a const reference. It visits 32 × 18 cells. Each cell represents one enlarged world pixel. tileColor computes the color on demand. No map array is needed yet.
6. The gold tile stays at world (32,18). At reset the camera starts at (16,9), so the tile appears at screen cell (16,9). Tap D once. The camera becomes (17,9), the tile appears at (15,9), and its top-left pixel becomes (420,252). Down increases y.
7. Escape or the close button ends the loop. Release the renderer before destroying its window.

## Individual sign-off

Each person takes the keyboard on their own machine. Rotate the person explaining each step.

- [ ] Build from the extracted source and open the 896 × 504 window.
- [ ] Test both key layouts. Hold each direction until the view stops. R recenters. Test Escape and the close button on separate runs.
- [ ] Predict the result of changing cell from 28 to 20. Rebuild and check for a 640 × 360 window with the same number of cells.
- [ ] Change the gold tile color or add a Home key binding for reset. Show the source change and running result.
- [ ] Explain the D key path, the coordinate calculation and the right boundary without reading this guide.

Keep columns and rows positive and no larger than the world. Keep cell above 1. Share source files only. Each teammate generates their own build folder.

## Next experiment

Replace tileColor's pattern with a stored grid of tile types. Keep the camera and input code unchanged. Explain why the world can change independently of the view.
