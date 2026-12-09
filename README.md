# C++ Scratchpad (Ubuntu 26.04 + Clang)

## 1. Build the DevContainer image

From the repo root on your host:

```bash
./run.sh
```

Then reopen the folder in the DevContainer from VS Code.

## 2. Configure, Build & Run

From `/workspace/project`:

```bash
# Configure (first time, or after editing CMakeLists.txt / CMakePresets.json)
cmake --preset clang-debug

# Build
cmake --build --preset clang-debug

# Run
./build/clang-debug/scratchpad

# Run with traceback
ASAN_OPTIONS=handle_abort=1 ./build/clang-debug/scratchpad

# To DEBUG
F5 + Run and Debug
```

### Release build

```bash
cmake --preset clang-release
cmake --build --preset clang-release
./build/clang-release/scratchpad
```

### Switch to C++20

Pass `-DCMAKE_CXX_STANDARD=20` when configuring, or update `CMAKE_CXX_STANDARD` in `CMakeLists.txt`:

```bash
cmake --preset clang-debug -DCMAKE_CXX_STANDARD=20
```
