# Lesson 1: CMake syntax aur target flow

CMake ek build description language aur tool hai. Yeh compiler ko manually har
command likhne se bachata hai aur Linux build ko repeatable banata hai.

## 1. Minimum CMake aur project

[CMakeLists.txt](../CMakeLists.txt) mein:

```cmake
cmake_minimum_required(VERSION 3.20)

project(pulse LANGUAGES CXX)
```

- `cmake_minimum_required`: CMake 3.20 ya newer required.
- `project`: project name `pulse`.
- `LANGUAGES CXX`: C++ compiler/toolchain use karna hai.
- CMake syntax mein `command(argument argument)` format hota hai.

## 2. C++20 settings

```cmake
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
```

- `set(VAR value)` CMake variable assign karta hai.
- `CMAKE_CXX_STANDARD 20` C++20 mode request karta hai.
- `_REQUIRED ON` means C++20 unavailable ho to configure fail hona chahiye.
- `_EXTENSIONS OFF` means ISO C++ mode ko compiler-specific extensions se
  prefer karta hai.

## 3. Testing enable karna

```cmake
enable_testing()
```

Ye CMake/CTest test metadata generation enable karta hai. Sirf test executable
banane se CTest ko automatically test run nahi pata; test ko `add_test()` se
register bhi karna padta hai.

## 4. Subdirectories

```cmake
add_subdirectory(src)
add_subdirectory(tests)
```

- `src/CMakeLists.txt` process hoga.
- `tests/CMakeLists.txt` process hoga.
- Subdirectory ke andar generated files usi source-relative build location mein
  bante hain, example: `build/src/pulse`.

`add_subdirectory` us folder ki CMake configuration ko include karta hai; ye
runtime `cd` ka replacement nahi hai.

## 5. Executable target

[src/CMakeLists.txt](../src/CMakeLists.txt):

```cmake
add_executable(pulse main.cpp)
```

Parts:

1. `add_executable`: CMake ko executable target banana hai.
2. `pulse`: target/executable name.
3. `main.cpp`: target mein include karne wali source file.

CMake roughly ye build relation banata hai:

```text
main.cpp
   | compile
main.cpp.o
   | link
pulse
```

Actual compiler command build files se inspect ho sakta hai:

```bash
cmake --build build --verbose
```

## 6. Test executable aur registration

[tests/CMakeLists.txt](../tests/CMakeLists.txt):

```cmake
add_executable(pulse_smoke_test smoke_test.cpp)
add_test(NAME pulse_smoke_test COMMAND pulse_smoke_test)
```

`add_executable` binary banata hai. `add_test` CTest ko command register karta hai.

```text
add_executable -> binary available hota hai
add_test       -> CTest ko binary run karne ka instruction
```

## 7. Configure aur build phases

```bash
cmake -S . -B build
```

Configure phase:

- CMakeLists files read hoti hain.
- Compiler ki availability check hoti hai.
- C++ standard aur targets resolve hotay hain.
- `build/` mein Make/Ninja build metadata generate hota hai.

```bash
cmake --build build
```

Build phase:

- Changed source files compile hoti hain.
- Object files link hotay hain.
- Existing executable rebuild required nahi hota jab source change nahi hua.

```bash
ctest --test-dir build --output-on-failure
```

Test phase:

- CTest registered tests ko execute karta hai.
- Har test ka process exit code dekhta hai.
- `0` pass, non-zero fail.

## 8. Small CMake vocabulary

- **Target:** executable, library, ya custom build output.
- **Source:** `.cpp`, `.c`, ya resource jo target banate hain.
- **Configure:** source instructions ko build files mein convert karna.
- **Build:** compiler/linker run karna.
- **Test:** executable/process run karke pass/fail dekhna.
- **Generator:** CMake ka output format, Linux par normally Unix Makefiles ya
  Ninja.
